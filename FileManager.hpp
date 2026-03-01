#pragma once

#include <string>
#include <vector>

#include "Group.hpp"

class FileManager {
public:
    static bool saveGroup(const Group& group, const std::string& filename);
    static bool loadGroup(Group& group,
        const std::string& filename,
        std::vector<Student*>& createdStudents);
};