#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cstring>
#include <cstdint>
#define _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_DEPRECATE
#pragma warning(disable : 4996)

double calculateAverage(const double* arr, int size);
double findMax(const double* arr, int size);
double findMin(const double* arr, int size);
int countAboveThreshold(const double* arr, int size, double threshold);
void task1();

void task2();
double calculateStudentAverage(const std::vector<double>& grades);
void calculateAllAverages(const std::vector<std::vector<double>>& grades,
    std::vector<double>& studentAverages,
    std::vector<double>& subjectAverages);
int findBestStudent(const std::vector<double>& studentAverages);

void task3();
void task4();
void task5();

bool validateGrade(double grade);
double getValidResponse();
double getValidGrade();
void clearInputStream();


void task1() {
    std::cout << "\nTASK 1: Storing Student Grades\n";

    int N;
    std::cout << "Enter the number of students: ";
    N = getValidResponse();

    double* grades = new double[N];

    for (int i = 0; i < N; i++) {
        std::cout << "Enter the average grade for the student #" << i + 1 << " (1-5): ";
        grades[i] = getValidGrade();
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nResults:\n";
    std::cout << "Average grade of all students: " << calculateAverage(grades, N) << "\n";
    std::cout << "Maximum grade: " << findMax(grades, N) << "\n";
    std::cout << "Minimum grade: " << findMin(grades, N) << "\n";

    double threshold;
    std::cout << "Enter the threshold to count students above: ";
    std::cin >> threshold;
    std::cout << "Number of students with grade above " << threshold << ": "
        << countAboveThreshold(grades, N, threshold) << "\n";

    delete[] grades;
}

// Task 2: Multidimensional vector
void task2() {
    std::cout << "\nTASK 2: Multiple Subjects\n";

    int N, M;
    std::cout << "Enter the number of students: ";
    N = getValidResponse();
    std::cout << "Enter the number of subjects: ";
    M = getValidResponse();

    std::vector<std::vector<double>> grades(N, std::vector<double>(M));

    for (int i = 0; i < N; ++i) {
        std::cout << "Student #" << i + 1 << ":\n";
        for (int j = 0; j < M; ++j) {
            std::cout << "  Grade for subject " << j + 1 << " (0-5): ";
            grades[i][j] = getValidGrade();
        }
    }

    std::vector<double> studentAverages(N);
    std::vector<double> subjectAverages(M);

    calculateAllAverages(grades, studentAverages, subjectAverages);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nStudent averages:\n";
    for (int i = 0; i < N; ++i) {
        std::cout << "Student #" << i + 1 << ": " << studentAverages[i] << "\n";
    }

    std::cout << "\nSubject averages:\n";
    for (int j = 0; j < M; ++j) {
        std::cout << "Subject #" << j + 1 << ": " << subjectAverages[j] << "\n";
    }

    int bestStudent = findBestStudent(studentAverages);
    if (bestStudent != -1) {
        std::cout << "\nBest student: Student #" << bestStudent + 1
            << " with average " << studentAverages[bestStudent] << "\n";
    }
}

void task3() {
    std::cout << "\nTASK 3: Sorting Students\n";

    int N;
    std::cout << "Enter number of students: ";
    N = getValidResponse();


    std::vector<double> grades(N);
    for (int i = 0; i < N; ++i) {
        std::cout << "Enter average grade for student " << i + 1 << ": ";
        grades[i] = getValidGrade();
    }

    std::vector<std::pair<int, double>> studentPairs;
    for (int i = 0; i < N; ++i) {
        studentPairs.emplace_back(i, grades[i]);
    }

    double threshold = 4.0;
    int x = 10;

    auto lambda1 = [threshold](const std::pair<int, double>& a, const std::pair<int, double>& b) {
            return a.second > b.second;
        };

    std::sort(studentPairs.begin(), studentPairs.end(), [](const std::pair<int, double>& a, const std::pair<int, double>& b) {
            if (a.second != b.second) {
                return a.second > b.second;
            }
            return a.first < b.first;
        });

    std::cout << "\nSorted list of students:\n";
    for (const auto& pair : studentPairs) {
        std::cout << "Student #" << pair.first + 1 << ": "
            << std::fixed << std::setprecision(2) << pair.second << "\n";
    }
}

void task4() {
    std::cout << "\nTASK 4: Filtering Students\n";

    int N;
    std::cout << "Enter number of students: ";
    N = getValidResponse();

    std::vector<double> grades(N);
    for (int i = 0; i < N; ++i) {
        std::cout << "Enter the average grade for the student #" << i + 1 << ": ";
        grades[i] = getValidGrade();
    }

    int excellent = 0;
    int atRisk = 0;

    for (double grade : grades) {
        if (grade >= 4.5) excellent++;
        if (grade < 3.0) atRisk++;
    }

    std::cout << "\nStatistics before filtering:\n";
    std::cout << "Excellent students (>=4.5): " << excellent << "\n";
    std::cout << "Students at risk (<3.0): " << atRisk << "\n";

    double threshold;
    std::cout << "\nEnter the threshold for removing students: ";
    std::cin >> threshold;

    auto it = std::remove_if(grades.begin(), grades.end(), [threshold](double grade) {
            return grade < threshold;
        });

    grades.erase(it, grades.end());

    std::cout << "Students remaining after filtering: " << grades.size() << "\n";

    if (!grades.empty()) {
        std::cout << "Average grades of the remaining students:\n";
        for (size_t i = 0; i < grades.size(); ++i) {
            std::cout << "Student #" << i + 1 << ": " << grades[i] << "\n";
        }
    }
}

#pragma pack(push, 1)
struct FileHeader {
    char signature[4];  // "GRD1"
    uint32_t version;
    uint32_t studentCount;
};
#pragma pack(pop)

void task5() {
    std::cout << "\nTASK 5: Binary File Operations\n";

    std::cout << "Header structure size: " << sizeof(FileHeader) << " bytes\n";

    int N, M;
    std::cout << "Enter number of students: ";
    N = getValidResponse();
    std::cout << "Enter number of subjects: ";
    M = getValidResponse();

    std::vector<std::vector<double>> grades(N, std::vector<double>(M));

    for (int i = 0; i < N; ++i) {
        std::cout << "Student #" << i + 1 << ":\n";
        for (int j = 0; j < M; ++j) {
            std::cout << "  Grade for subject #" << j + 1 << ": ";
            grades[i][j] = getValidGrade();
        }
    }

    std::string filename = "grades.bin";
    FILE* file = fopen(filename.c_str(), "wb");

    if (file) {
        FileHeader header = { {'G', 'R', 'D', '1'}, 1, static_cast<uint32_t>(N) };
        fwrite(&header, sizeof(FileHeader), 1, file);
        fwrite(&M, sizeof(int), 1, file);

        for (int i = 0; i < N; ++i) {
            fwrite(grades[i].data(), sizeof(double), M, file);
        }

        fclose(file);
        std::cout << "Data saved to file " << filename << "\n";

        file = fopen(filename.c_str(), "rb");
        if (file) {
            FileHeader readHeader;
            fread(&readHeader, sizeof(FileHeader), 1, file);

            if (readHeader.signature[0] == 'G' &&
                readHeader.signature[1] == 'R' &&
                readHeader.signature[2] == 'D' &&
                readHeader.signature[3] == '1') {

                std::cout << "Signature valid, version: " << readHeader.version << "\n";

                int readM;
                fread(&readM, sizeof(int), 1, file);

                std::vector<std::vector<double>> readGrades(readHeader.studentCount, std::vector<double>(readM));

                for (uint32_t i = 0; i < readHeader.studentCount; ++i) {
                    fread(readGrades[i].data(), sizeof(double), readM, file);
                }

                std::cout << "Data successfully loaded from file:\n";
                for (uint32_t i = 0; i < readHeader.studentCount; ++i) {
                    std::cout << "Student " << i + 1 << ": ";
                    for (int j = 0; j < readM; ++j) {
                        std::cout << readGrades[i][j] << " ";
                    }
                    std::cout << "\n";
                }
            }
            else {
                std::cout << "Error: invalid file signature!\n";
            }
            fclose(file);
        }
    }
    else {
        std::cout << "Error opening file for writing!\n";
        fclose(file);
    }
}

double calculateAverage(const double* arr, int size) {
    if (size <= 0) return 0;
    double sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += arr[i];
    }
    return sum / size;
}

double findMax(const double* arr, int size) {
    if (size <= 0) return 0;
    double max = arr[0];
    for (int i = 1; i < size; ++i) {
        if (arr[i] > max) max = arr[i];
    }
    return max;
}

double findMin(const double* arr, int size) {
    if (size <= 0) return 0;
    double min = arr[0];
    for (int i = 1; i < size; ++i) {
        if (arr[i] < min) min = arr[i];
    }
    return min;
}

int countAboveThreshold(const double* arr, int size, double threshold) {
    int count = 0;
    for (int i = 0; i < size; ++i) {
        if (arr[i] > threshold) count++;
    }
    return count;
}

double calculateStudentAverage(const std::vector<double>& grades) {
    if (grades.empty()) return 0;
    double sum = 0;
    for (double grade : grades) {
        sum += grade;
    }
    return sum / grades.size();
}

void calculateAllAverages(const std::vector<std::vector<double>>& grades,
    std::vector<double>& studentAverages,
    std::vector<double>& subjectAverages) {
    int N = grades.size();
    int M = grades[0].size();

    for (int i = 0; i < N; ++i) {
        studentAverages[i] = calculateStudentAverage(grades[i]);
    }

    for (int j = 0; j < M; ++j) {
        double sum = 0;
        for (int i = 0; i < N; ++i) {
            sum += grades[i][j];
        }
        subjectAverages[j] = sum / N;
    }
}

int findBestStudent(const std::vector<double>& studentAverages) {
    if (studentAverages.empty()) return -1;

    int bestIndex = 0;
    for (size_t i = 1; i < studentAverages.size(); ++i) {
        if (studentAverages[i] > studentAverages[bestIndex]) {
            bestIndex = i;
        }
    }
    return bestIndex;
}

bool validateGrade(double grade) {
    return grade >= 0 && grade <= 5;
}

double getValidGrade() {
    double grade;
    while (true) {
        std::cin >> grade;
        if (std::cin.fail() == true || validateGrade(grade) == false) {
            std::cin.clear();
            clearInputStream();
            std::cout << "Error! Enter a number between 0 and 5: ";
        }
        else {
            break;
        }
    }
    return grade;
}

double getValidResponse() {
    int input;
    while (true) {
        std::cin >> input;
        if (std::cin.fail() == true || input <= 0) {
            std::cin.clear();
            clearInputStream();
            std::cout << "Error! The number must be positive: ";
        }
        else {
            break;
        }
    }
    return input;
}

void clearInputStream() {
    std::cin.ignore(100000, '\n');
}

int main() {
    int choice;
    do {
        std::cout << "\n=== PROJECT 1 MENU (Tasks 1-5) ===\n";
        std::cout << "1. Task 1\n";
        std::cout << "2. Task 2\n";
        std::cout << "3. Task 3\n";
        std::cout << "4. Task 4\n";
        std::cout << "5. Task 5\n";
        std::cout << "0. Exit\n";
        std::cout << "Select task: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            clearInputStream();
            choice = -1;
        }

        switch (choice) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case 4: task4(); break;
        case 5: task5(); break;
        case 0: std::cout << "Exiting program.\n"; break;
        default: std::cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}