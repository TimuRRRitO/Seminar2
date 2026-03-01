#include <iostream>
#include <limits>
#include <vector>

#include "Person.hpp"
#include "Student.hpp"
#include "Teacher.hpp"
#include "RecordBook.hpp"
#include "Group.hpp"
#include "FileManager.hpp"

double readGrade() {
    while (true) {
        double value{};
        std::cin >> value;

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Input error. Try again: ";
            continue;
        }

        if (value < 0.0 || value > 5.0) {
            std::cout << "Grade must be between 0 and 5. Try again: ";
            continue;
        }

        return value;
    }
}

int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        int value{};
        std::cin >> value;

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Input error. Enter an integer.\n";
            continue;
        }

        if (value < minVal || value > maxVal) {
            std::cout << "Number must be between " << minVal
                << " and " << maxVal << ".\n";
            continue;
        }

        return value;
    }
}

void printGroupStats(const Group& group) {
    int excellentCount = 0;
    int atRiskCount = 0;
    const double excellentThreshold = 4.5;
    const double atRiskThreshold = 3.0;

    for (const auto* s : group.getStudents()) {
        if (!s) {
            continue;
        }
        const double avg = s->getAverage();
        if (avg >= excellentThreshold) {
            ++excellentCount;
        }
        if (avg < atRiskThreshold) {
            ++atRiskCount;
        }
    }

    std::cout << "\nGroup statistics:\n";
    std::cout << "  Group average: "
        << group.calculateAverage() << '\n';
    std::cout << "  Excellent students (>= " << excellentThreshold
        << "): " << excellentCount << '\n';
    std::cout << "  Students at risk (< "
        << atRiskThreshold << "): " << atRiskCount << '\n';
}

void findStudentByName(const Group& group) {
    std::cout << "Enter student name to search: ";
    std::string name;
    std::cin >> name;

    bool found = false;
    for (const auto* s : group.getStudents()) {
        if (s && s->getName() == name) {
            std::cout << "Student found:\n";
            s->print();
            found = true;
        }
    }

    if (!found) {
        std::cout << "Student with name \"" << name << "\" not found in group.\n";
    }
}

int main() {
    std::vector<Student*> ownedStudents;
    std::vector<Teacher*> ownedTeachers;

    auto* s1 = new Student("Ivanov", "RB001");
    auto* s2 = new Student("Petrova", "RB002");
    auto* s3 = new Student("Sidorov", "RB003");

    ownedStudents.push_back(s1);
    ownedStudents.push_back(s2);
    ownedStudents.push_back(s3);

    std::cout << "Enter 3 grades for student Ivanov:\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "  Grade " << (i + 1) << ": ";
        s1->addGrade(readGrade());
    }

    std::cout << "Enter 3 grades for student Petrova:\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "  Grade " << (i + 1) << ": ";
        s2->addGrade(readGrade());
    }

    std::cout << "Enter 3 grades for student Sidorov:\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "  Grade " << (i + 1) << ": ";
        s3->addGrade(readGrade());
    }

    auto* t1 = new Teacher("Smith", "Math");
    ownedTeachers.push_back(t1);

    std::vector<Person*> people;
    people.push_back(s1);
    people.push_back(s2);
    people.push_back(t1);

    std::cout << "\nPeople list (Person*):\n";
    for (const auto* p : people) {
        p->print();
    }

    Group group("IU8-11");
    group.addStudent(s1);
    group.addStudent(s2);
    group.addStudent(s3);

    Group loadedGroup("EMPTY");
    std::vector<Student*> loadedStudents;

    const std::string filename = "group.bin";
    bool running = true;
    while (running) {
        std::cout << "\n=== Menu ===\n";
        std::cout << "1. Show group\n";
        std::cout << "2. Sort group by average grade\n";
        std::cout << "3. Filter students by average grade threshold\n";
        std::cout << "4. Show group statistics\n";
        std::cout << "5. Find student by name\n";
        std::cout << "6. Save group to file\n";
        std::cout << "7. Load group from file\n";
        std::cout << "0. Exit\n";

        int choice = readIntInRange("Your choice: ", 0, 7);

        switch (choice) {
        case 1:
            group.printStudents();
            break;
        case 2:
            group.sortByAverage();
            std::cout << "Group sorted by average grade.\n";
            group.printStudents();
            break;
        case 3: {
            double threshold = 0.0;
            while (true) {
                std::cout << "Enter average grade threshold (0..5): ";
                std::cin >> threshold;

                if (!std::cin) {
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Input error. Enter a number.\n";
                    continue;
                }

                if (threshold < 0.0 || threshold > 5.0) {
                    std::cout << "Threshold must be between 0 and 5.\n";
                    continue;
                }

                break;
            }

            group.filterByAverage(threshold);
            std::cout << "Group after filtering (average >= "
                << threshold << "):\n";
            group.printStudents();
            break;
        }
        case 4:
            printGroupStats(group);
            break;
        case 5:
            findStudentByName(group);
            break;
        case 6:
            if (FileManager::saveGroup(group, filename)) {
                std::cout << "Group saved to file \"" << filename
                    << "\".\n";
            }
            break;
        case 7: {
            loadedGroup = Group("EMPTY");
            loadedStudents.clear();

            if (FileManager::loadGroup(loadedGroup,
                filename,
                loadedStudents)) {
                std::cout << "Group successfully loaded from file:\n";
                loadedGroup.printStudents();

                ownedStudents.insert(ownedStudents.end(),
                    loadedStudents.begin(),
                    loadedStudents.end());
            }
            break;
        }
        case 0:
            running = false;
            break;
        default:
            break;
        }
    }

    for (Student* s : ownedStudents) {
        delete s;
    }
    for (Teacher* t : ownedTeachers) {
        delete t;
    }

    return 0;
}