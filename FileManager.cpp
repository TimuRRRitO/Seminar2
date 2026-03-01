#include "FileManager.hpp"

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>

#pragma pack(push, 1)
struct FileHeader {
    char signature[4];
    std::uint32_t version;
    std::uint32_t count;
};
#pragma pack(pop)

static const char ExpectedSignature[4] = { 'G', 'R', 'P', '1' };
static const std::uint32_t ExpectedVersion = 1;

bool FileManager::saveGroup(const Group& group, const std::string& filename) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        std::cerr << "Failed to open file for writing: "
            << filename << '\n';
        return false;
    }

    const auto& students = group.getStudents();

    FileHeader header{};
    std::memcpy(header.signature, ExpectedSignature, 4);
    header.version = ExpectedVersion;
    header.count = static_cast<std::uint32_t>(students.size());

    std::cout << "FileHeader size: "
        << sizeof(FileHeader) << " bytes\n";

    out.write(reinterpret_cast<const char*>(&header), sizeof(header));

    std::uint32_t groupNameSize =
        static_cast<std::uint32_t>(group.getName().size());
    out.write(reinterpret_cast<const char*>(&groupNameSize),
        sizeof(groupNameSize));
    out.write(group.getName().data(), groupNameSize);

    for (const auto* s : students) {
        if (!s) {
            continue;
        }

        const std::string& name = s->getName();
        const std::string& recordNumber = s->getRecordBook().getNumber();
        const auto& grades = s->getRecordBook().getGrades();

        std::uint32_t nameSize = static_cast<std::uint32_t>(name.size());
        std::uint32_t recordSize =
            static_cast<std::uint32_t>(recordNumber.size());
        std::uint32_t gradesCount =
            static_cast<std::uint32_t>(grades.size());

        out.write(reinterpret_cast<const char*>(&nameSize), sizeof(nameSize));
        out.write(name.data(), nameSize);

        out.write(reinterpret_cast<const char*>(&recordSize),
            sizeof(recordSize));
        out.write(recordNumber.data(), recordSize);

        out.write(reinterpret_cast<const char*>(&gradesCount),
            sizeof(gradesCount));
        if (!grades.empty()) {
            out.write(reinterpret_cast<const char*>(grades.data()),
                sizeof(double) * grades.size());
        }
    }

    return true;
}

bool FileManager::loadGroup(Group& group,
    const std::string& filename,
    std::vector<Student*>& createdStudents) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) {
        std::cerr << "Failed to open file for reading: "
            << filename << '\n';
        return false;
    }

    FileHeader header{};
    in.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (!in) {
        std::cerr << "Error reading file header.\n";
        return false;
    }

    if (std::memcmp(header.signature, ExpectedSignature, 4) != 0 ||
        header.version != ExpectedVersion) {
        std::cerr << "Invalid file signature or version.\n";
        return false;
    }

    std::uint32_t groupNameSize = 0;
    in.read(reinterpret_cast<char*>(&groupNameSize), sizeof(groupNameSize));
    if (!in) {
        std::cerr << "Error reading group name length.\n";
        return false;
    }

    std::string groupName(groupNameSize, '\0');
    in.read(&groupName[0], groupNameSize);
    if (!in) {
        std::cerr << "Error reading group name.\n";
        return false;
    }
    group.setName(groupName);

    for (std::uint32_t i = 0; i < header.count; ++i) {
        std::uint32_t nameSize = 0;
        in.read(reinterpret_cast<char*>(&nameSize), sizeof(nameSize));
        if (!in) {
            std::cerr << "Error reading student name length.\n";
            return false;
        }

        std::string name(nameSize, '\0');
        in.read(&name[0], nameSize);
        if (!in) {
            std::cerr << "Error reading student name.\n";
            return false;
        }

        std::uint32_t recordSize = 0;
        in.read(reinterpret_cast<char*>(&recordSize), sizeof(recordSize));
        if (!in) {
            std::cerr << "Error reading record book number length.\n";
            return false;
        }

        std::string recordNumber(recordSize, '\0');
        in.read(&recordNumber[0], recordSize);
        if (!in) {
            std::cerr << "Error reading record book number.\n";
            return false;
        }

        std::uint32_t gradesCount = 0;
        in.read(reinterpret_cast<char*>(&gradesCount), sizeof(gradesCount));
        if (!in) {
            std::cerr << "Error reading grades count.\n";
            return false;
        }

        std::vector<double> grades(gradesCount);
        if (gradesCount > 0) {
            in.read(reinterpret_cast<char*>(grades.data()),
                sizeof(double) * gradesCount);
            if (!in) {
                std::cerr << "Error reading grades.\n";
                return false;
            }
        }

        auto* student = new Student(name, recordNumber);
        for (double g : grades) {
            student->addGrade(g);
        }

        createdStudents.push_back(student);
        group.addStudent(student);
    }

    return true;
}