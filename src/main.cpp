#include <iostream>
#include <string>
#include <vector>

class Faculty;
class Institute;
class ResearchAssociate;
class Lecturer;
class Course;
class Project;
class Participation;
class University;

// ---------- Employee (abstract) ----------
class Employee {
protected:
    int ssNo;
    std::string name;
    std::string email;
    Faculty* faculty;          // non-owning: faculty owns its structure, not employees
    static int counter;
public:
    Employee(int ssNo, const std::string& name, const std::string& email)
        : ssNo(ssNo), name(name), email(email), faculty(nullptr) {
        ++counter;
    }
    virtual ~Employee() = default;

    virtual void display() const = 0;

    int getSsNo() const { return ssNo; }
    std::string getName() const { return name; }
    std::string getEmail() const { return email; }
    void setFaculty(Faculty* f) { faculty = f; }
};
int Employee::counter = 0;

// ---------- AdministrativeEmployee ----------
class AdministrativeEmployee : public Employee {
public:
    AdministrativeEmployee(int ssNo, const std::string& name, const std::string& email)
        : Employee(ssNo, name, email) {}

    void display() const override {
        std::cout << "[AdministrativeEmployee] " << name
                  << ", email: " << email
                  << ", ssNo: " << ssNo << std::endl;
    }
    void performAdminTask() const {
        std::cout << "Administrative task performed by " << name << std::endl;
    }
};

// ---------- ResearchAssociate ----------
class ResearchAssociate : public Employee {
protected:
    std::string fieldOfStudy;
    std::vector<Institute*> institutes;        // non-owning
    std::vector<Participation*> participations; // non-owning (Project owns them)
public:
    ResearchAssociate(int ssNo, const std::string& name, const std::string& email,
                      const std::string& field)
        : Employee(ssNo, name, email), fieldOfStudy(field) {}

    void setInstitute(Institute* inst);
    void joinProject(Project* proj, int hours);

    std::string getFieldOfStudy() const { return fieldOfStudy; }

    void display() const override {
        std::cout << "[ResearchAssociate] " << name
                  << ", field: " << fieldOfStudy
                  << ", institutes: " << institutes.size()
                  << ", participations: " << participations.size() << std::endl;
    }
};

// ---------- Lecturer ----------
class Lecturer : public ResearchAssociate {
public:
    Lecturer(int ssNo, const std::string& name, const std::string& email,
             const std::string& field)
        : ResearchAssociate(ssNo, name, email, field) {}

    void teachCourse(Course* course);

    void display() const override {
        std::cout << "[Lecturer] " << name << ", field: " << fieldOfStudy << std::endl;
    }
};

// ---------- Course ----------
class Course {
private:
    int id;
    std::string name;
    float hours;
    std::vector<Lecturer*> lecturers; // non-owning
public:
    Course(int id, const std::string& name, float hours)
        : id(id), name(name), hours(hours) {}

    void addLecturer(Lecturer* lecturer) {
        if (lecturer) lecturers.push_back(lecturer);
    }

    int getId() const { return id; }
    std::string getName() const { return name; }

    void display() const {
        std::cout << "[Course] " << id << " " << name
                  << ", hours/week: " << hours
                  << ", lecturers: " << lecturers.size() << std::endl;
    }
};

// ---------- Participation ----------
class Participation {
private:
    int hours;
    ResearchAssociate* associate; // non-owning
    Project* project;             // non-owning
public:
    Participation(int hours, ResearchAssociate* assoc = nullptr, Project* proj = nullptr)
        : hours(hours), associate(assoc), project(proj) {}

    int getHours() const { return hours; }
    void setHours(int h) { hours = h; }
    void setAssociate(ResearchAssociate* a) { associate = a; }
    void setProject(Project* p) { project = p; }
};

// ---------- Project (owns its Participation objects) ----------
class Project {
private:
    std::string name;
    std::string start;
    std::string end;
    std::vector<Participation*> participations; // OWNING
public:
    Project(const std::string& name, const std::string& start, const std::string& end)
        : name(name), start(start), end(end) {}

    ~Project() {
        for (Participation* p : participations)
            delete p;
        participations.clear();
    }

    void addParticipation(Participation* p) {
        if (p) participations.push_back(p);
    }

    std::string getName() const { return name; }

    void display() const {
        std::cout << "[Project] " << name
                  << " (" << start << " - " << end << ")"
                  << ", participations: " << participations.size() << std::endl;
    }
};

// ---------- Institute ----------
class Institute {
private:
    std::string name;
    std::string address;
    Faculty* faculty;                       // non-owning (Faculty owns Institute)
    std::vector<ResearchAssociate*> associates; // non-owning
public:
    Institute(const std::string& name, const std::string& address)
        : name(name), address(address), faculty(nullptr) {}

    void addResearchAssociate(ResearchAssociate* ra);
    void setFaculty(Faculty* f) { faculty = f; }

    std::string getName() const { return name; }
    std::string getAddress() const { return address; }

    void display() const {
        std::cout << "[Institute] " << name
                  << ", address: " << address
                  << ", associates: " << associates.size() << std::endl;
    }
};

// ---------- Faculty (owns its Institute objects) ----------
class Faculty {
private:
    std::string name;
    Employee* dean;                    // non-owning
    std::vector<Institute*> institutes; // OWNING
    University* university;            // non-owning
public:
    explicit Faculty(const std::string& name)
        : name(name), dean(nullptr), university(nullptr) {}

    ~Faculty() {
        for (Institute* inst : institutes)
            delete inst;
        institutes.clear();
    }

    void addInstitute(Institute* inst) {
        if (inst) {
            institutes.push_back(inst);
            inst->setFaculty(this);
        }
    }

    void setDean(Employee* d) {
        dean = d;
        if (d) d->setFaculty(this);
    }

    std::string getName() const { return name; }

    void display() const {
        std::cout << "[Faculty] " << name
                  << ", dean: " << (dean ? dean->getName() : "none")
                  << ", institutes: " << institutes.size() << std::endl;
    }
};

// ---------- University (owns its Faculty objects) ----------
class University {
private:
    std::string name;
    std::vector<Faculty*> faculties; // OWNING
public:
    explicit University(const std::string& name) : name(name) {}

    ~University() {
        for (Faculty* f : faculties)
            delete f;
        faculties.clear();
    }

    void addFaculty(Faculty* f) {
        if (f) faculties.push_back(f);
    }

    std::string getName() const { return name; }

    void display() const {
        std::cout << "[University] " << name
                  << ", faculties: " << faculties.size() << std::endl;
    }
};

// ====================== Implementations ======================

void ResearchAssociate::setInstitute(Institute* inst) {
    if (inst) institutes.push_back(inst);
}

void ResearchAssociate::joinProject(Project* proj, int hours) {
    // Project owns the Participation object
    Participation* p = new Participation(hours, this, proj);
    participations.push_back(p);
    if (proj) proj->addParticipation(p);
}

void Lecturer::teachCourse(Course* course) {
    if (course) course->addLecturer(this);
}

void Institute::addResearchAssociate(ResearchAssociate* ra) {
    if (ra) {
        associates.push_back(ra);
        ra->setInstitute(this);
    }
}

// ====================== main ======================
int main() {
    std::string uniName;
    std::cout << "Введите название университета: ";
    std::getline(std::cin, uniName);

    // University owns faculties -> will delete them in its destructor
    University uni(uniName);

    Faculty* fac = new Faculty("Факультет информатики");
    uni.addFaculty(fac);

    // Faculty owns institute -> will delete it in its destructor
    Institute* inst = new Institute("Кафедра программирования", "ул. Ленина, 1");
    fac->addInstitute(inst);

    // Employees are owned by main
    AdministrativeEmployee* admin =
        new AdministrativeEmployee(1, "Админ", "admin@uni.ru");
    ResearchAssociate* ra =
        new ResearchAssociate(2, "Иван Иванов", "ivan@uni.ru", "ИИ");
    Lecturer* lect =
        new Lecturer(3, "Петр Петров", "petr@uni.ru", "Базы данных");

    inst->addResearchAssociate(ra);
    inst->addResearchAssociate(lect);
    fac->setDean(admin);

    // Course is owned by main
    Course* course = new Course(101, "C++ для начинающих", 4.0f);
    lect->teachCourse(course);

    // Project owns Participation objects
    Project* proj = new Project("UML Lab", "2025-01-01", "2025-06-01");
    ra->joinProject(proj, 10);

    uni.display();
    fac->display();
    inst->display();
    ra->display();
    lect->display();
    course->display();
    proj->display();

    // Delete only what main owns directly.
    // Faculties are deleted by University destructor,
    // Institutes by Faculty destructor,
    // Participations by Project destructor.
    delete course;
    delete proj;
    delete lect;
    delete ra;
    delete admin;

    return 0; // ~University() deletes fac -> ~Faculty() deletes inst
}
