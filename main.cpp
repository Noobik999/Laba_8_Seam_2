#include <iostream>
#include <string>
#include <set>
#include <unordered_set>
#include <fstream>

class Student {
private:
    int id;
    std::string surname;
    std::string name;
    double averageGrade;

public:
    Student() : id(0), surname(""), name(""), averageGrade(0.0) {}

    Student(int id, const std::string& surname, const std::string& name, double avg)
        : id(id), surname(surname), name(name), averageGrade(avg) {}

    bool operator<(const Student& other) const {
        if (surname != other.surname)
            return surname < other.surname;
        if (name != other.name)
            return name < other.name;
        return id < other.id;
    }

    bool operator==(const Student& other) const {
        return id == other.id;
    }

    friend std::ostream& operator<<(std::ostream& os, const Student& s) {
        os << s.id << " " << s.surname << " " << s.name << " " << s.averageGrade;
        return os;
    }

    int getId() const { return id; }
};

namespace std {
    template<>
    struct hash<Student> {
        size_t operator()(const Student& s) const {
            hash<int> intHasher;
            return 2946901 * intHasher(s.getId());
        }
    };
}

int main() {
    std::ifstream file("students.txt");
    if (!file) {
        std::cerr << "Error opening file!" << std::endl;
        return 1;
    }

    std::set<Student> studentSet;
    std::unordered_set<Student> studentUnorderedSet;

    int id;
    std::string surname, name;
    double avg;

    while (file >> id >> surname >> name >> avg) {
        Student s(id, surname, name, avg);
        studentSet.insert(s);
        studentUnorderedSet.insert(s);
    }
    file.close();

    std::cout << "set: \n";
    for (const auto& student : studentSet) {
        std::cout << student << std::endl;
    }

    std::cout << "\nunordered_set:\n";
    for (const auto& student : studentUnorderedSet) {
        std::cout << student << std::endl;
    }

    return 0;
}