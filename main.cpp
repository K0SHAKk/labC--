#include <boost/crc.hpp>
#include <boost/filesystem.hpp>
#include <boost/program_options.hpp>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = boost::filesystem;
namespace po = boost::program_options;

// Данные файла, прошедшего фильтрацию.
struct FileInfo {
    fs::path path;
    std::uintmax_t size = 0;
    std::vector<std::uint32_t> blockHashes;
};

// Перевод строки в нижний регистр для сравнения без учёта регистра.
std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

// Сопоставление имени с маской: '*' — любая последовательность,
// '?' — один произвольный символ.
bool matchesMask(const std::string& fileName, const std::string& fileMask) {
    const std::string name = toLower(fileName);
    const std::string mask = toLower(fileMask);
    std::size_t namePos = 0, maskPos = 0;
    std::size_t lastStar = std::string::npos, starMatchPos = 0;

    // Двигаемся одновременно по имени и по маске.
    while (namePos < name.size()) {
        if (maskPos < mask.size() &&
            (mask[maskPos] == '?' || mask[maskPos] == name[namePos])) {
            ++namePos;
            ++maskPos;
        } else if (maskPos < mask.size() && mask[maskPos] == '*') {
            // Запоминаем позицию '*': если следующее сравнение не удалось,
            // попробуем сопоставить '*' ещё с одним символом имени.
            lastStar = maskPos++;
            starMatchPos = namePos;
        } else if (lastStar != std::string::npos) {
            maskPos = lastStar + 1;
            namePos = ++starMatchPos;
        } else {
            return false;
        }
    }
    while (maskPos < mask.size() && mask[maskPos] == '*') {
        ++maskPos;
    }
    return maskPos == mask.size();
}

// Проверка: совпадает ли путь с исключённым каталогом или находится внутри него.
bool isExcluded(const fs::path& path, const std::vector<fs::path>& excludedDirs) {
    const std::string pathText = fs::absolute(path).string();
    for (const fs::path& excluded : excludedDirs) {
        // Проверяем как сам каталог, так и все его вложенные пути.
        const std::string excludedText = fs::absolute(excluded).string();
        const bool isChild = pathText.size() > excludedText.size() &&
            pathText.compare(0, excludedText.size(), excludedText) == 0 &&
            (pathText[excludedText.size()] == '\\' ||
             pathText[excludedText.size()] == '/');
        if (path == excluded || isChild) {
            return true;
        }
    }
    return false;
}

// CRC32 одного блока байтов.
std::uint32_t crc32(const char* data, std::size_t size) {
    // Объект CRC32 получает последовательность байтов и возвращает число-хэш.
    boost::crc_32_type calculator;
    calculator.process_bytes(data, size);
    return calculator.checksum();
}

// Чтение файла блоками размера blockSize и получение хэша каждого блока.
std::vector<std::uint32_t> hashFile(const fs::path& path, std::size_t blockSize) {
    // binary важен: файл читается как байты без преобразования переводов строк.
    std::ifstream input(path.string(), std::ios::binary);
    if (!input) {
        throw std::runtime_error("cannot open file: " + path.string());
    }

    // Буфер переиспользуется для всех блоков, поэтому память не растёт вместе с файлом.
    std::vector<char> buffer(blockSize);
    std::vector<std::uint32_t> hashes;
    while (input) {
        // Пытаемся прочитать ровно один блок.
        input.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const std::streamsize bytesRead = input.gcount();
        if (bytesRead > 0) {
            // Последний неполный блок хэшируется по фактически прочитанным байтам.
            hashes.push_back(crc32(buffer.data(), static_cast<std::size_t>(bytesRead)));
        }
    }
    return hashes;
}

// Поиск файлов и применение фильтров командной строки.
std::vector<FileInfo> collectFiles(
    const std::vector<std::string>& directories,
    const std::vector<fs::path>& excludedDirs,
    int maxDepth,
    std::uintmax_t minSize,
    const std::vector<std::string>& masks) {
    std::vector<FileInfo> result;

    // Обрабатываем каждый каталог, переданный через --scan-dir.
    for (const std::string& directory : directories) {
        const fs::path root = fs::absolute(directory);
        if (!fs::exists(root) || !fs::is_directory(root)) {
            continue;
        }

        // Итератор автоматически заходит во вложенные каталоги.
        for (fs::recursive_directory_iterator it(root), end; it != end; ++it) {
            const fs::path path = it->path();
            if (isExcluded(path, excludedDirs) || !fs::is_regular_file(path)) {
                continue;
            }

            // Уровень файла: 0 — прямо в корне, 1 — во вложенном каталоге и т.д.
            int depth = 0;
            for (fs::path parent = path.parent_path(); parent != root &&
                 parent != parent.root_path(); parent = parent.parent_path()) {
                ++depth;
            }
            if (maxDepth >= 0 && depth > maxDepth) {
                continue;
            }

            // Если маски не заданы, разрешены все имена.
            const bool matchesAnyMask = masks.empty() ||
                std::any_of(masks.begin(), masks.end(), [&](const std::string& mask) {
                    return matchesMask(path.filename().string(), mask);
                });
            if (!matchesAnyMask) {
                continue;
            }

            const std::uintmax_t size = fs::file_size(path);
            if (size >= minSize) {
                result.push_back({path, size, {}});
            }
        }
    }
    return result;
}

int main(int argc, char** argv) {
    try {
        // Переменные, в которые будут записаны параметры пользователя.
        std::vector<std::string> directories, excludedNames, masks;
        int maxDepth = 0;
        std::uintmax_t minSize = 1;
        std::size_t blockSize = 4096;
        std::string hashName = "crc32";

        // Описание параметров командной строки.
        // У каждого параметра есть длинная форма (--scan-dir) и короткая (-d).
        po::options_description options("Options");
        options.add_options()
            ("help,h", "show help")
            ("scan-dir,d", po::value<std::vector<std::string>>(&directories)->multitoken(), "directories to scan")
            ("exclude,e", po::value<std::vector<std::string>>(&excludedNames)->multitoken(), "directories to exclude")
            ("depth,l", po::value<int>(&maxDepth)->default_value(0), "scan depth; -1 means unlimited")
            ("min-size,m", po::value<std::uintmax_t>(&minSize)->default_value(1), "minimum file size")
            ("mask,f", po::value<std::vector<std::string>>(&masks)->multitoken(), "allowed file masks")
            ("block-size,b", po::value<std::size_t>(&blockSize)->default_value(4096), "size of one input block")
            ("hash,H", po::value<std::string>(&hashName)->default_value("crc32"), "hash algorithm: crc32");

        // Разбираем argc/argv и сохраняем значения в объявленные выше переменные.
        po::variables_map values;
        po::store(po::parse_command_line(argc, argv, options), values);
        po::notify(values);
        if (values.count("help") || !values.count("scan-dir")) {
            std::cout << options << '\n';
            return values.count("help") ? 0 : 1;
        }
        if (blockSize == 0 || toLower(hashName) != "crc32") {
            throw std::runtime_error("only crc32 is supported and block size must be positive");
        }

        // Преобразуем исключения в абсолютные пути, чтобы сравнение было надёжным.
        std::vector<fs::path> excludedDirs;
        for (const std::string& name : excludedNames) {
            excludedDirs.push_back(fs::absolute(name));
        }
        // На этом этапе читается только информация о файлах и их размер.
        // Содержимое будет прочитано позже, только для прошедших фильтр файлов.
        std::vector<FileInfo> files = collectFiles(
            directories, excludedDirs, maxDepth, minSize, masks);

        // Ключ группы: размер файла и последовательность хэшей его блоков.
        // Одинаковый ключ означает одинаковое содержимое с точки зрения программы.
        using GroupKey = std::pair<std::uintmax_t, std::vector<std::uint32_t>>;
        std::map<GroupKey, std::vector<fs::path>> groups;
        for (FileInfo& file : files) {
            // Файл читается блоками, поэтому целиком загружать его в память не нужно.
            file.blockHashes = hashFile(file.path, blockSize);
            // Файл добавляется в группу с таким же размером и хэшами блоков.
            groups[{file.size, file.blockHashes}].push_back(file.path);
        }

        // Печатаем только группы, где найдено минимум два файла.
        bool firstGroup = true;
        for (const auto& [key, paths] : groups) {
            if (paths.size() < 2) {
                // Одиночный файл не является дубликатом, поэтому пропускаем его.
                continue;
            }
            if (!firstGroup) {
                std::cout << '\n';
            }
            firstGroup = false;
            for (const fs::path& path : paths) {
                std::cout << path.string() << '\n';
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 2;
    }
}


