#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <limits>
using namespace std;

// Basic class representing a subject and its units.
class Subject{
public:
    string subjectCode, title, courseOutcomes;
    int semester;
    vector<string> unitIDs, unitNames;

    Subject() { semester = 1; }
    Subject(string code, string name, int sem, string outcomes)
        : subjectCode(code), title(name), semester(sem), courseOutcomes(outcomes) {}

    void addUnit(string id, string name) {
        unitIDs.push_back(id);
        unitNames.push_back(name);
    }
    void display() const {
        cout << "Subject Code: " << subjectCode << "\nTitle: " << title
             << "\nSemester: " << semester << "\nCourse Outcomes: " << courseOutcomes << "\n";
        for (int i = 0; i < (int)unitIDs.size(); i++)
            cout << "  " << unitIDs[i] << " - " << unitNames[i] << "\n";
    }
};

class Unit {
public:
    string unitID, unitName, subjectCode;
    Unit() {}
    Unit(string id, string name, string code) : unitID(id), unitName(name), subjectCode(code) {}
};

class CognitiveLevel {
public:
    string levelID, levelName;
    CognitiveLevel() {}
    CognitiveLevel(string id, string name) : levelID(id), levelName(name) {}
    string getLevel() const { return levelName; }
};

class Question {
public:
    string questionID, questionText, questionType, difficulty, unitID, outcome, modelAnswer;
    int marks;
    bool active;

    Question() { marks = 0; active = true; }
    void display() const {
        cout << "ID: " << questionID << "\nQuestion: " << questionText
             << "\nType: " << questionType << "\nMarks: " << marks
             << "\nDifficulty: " << difficulty << "\nUnit: " << unitID
             << "\nOutcome: " << outcome << "\nModel Answer: " << modelAnswer
             << "\nStatus: " << (active ? "Active" : "Inactive") << "\n";
    }
};

class Blueprint {
public:
    string blueprintID, sectionStructure, unitCoverage, difficultyDistribution;
    int totalMarks, duration, questionCount;
    Blueprint() { totalMarks = duration = questionCount = 0; }

    // Operator overloading: compare blueprint total marks.
    bool operator==(const Blueprint &b) const { return totalMarks == b.totalMarks; }

    bool configureBlueprint() {
        cout << "Blueprint ID: "; cin >> blueprintID;
        cout << "Total marks: "; cin >> totalMarks;
        cout << "Duration in minutes: "; cin >> duration;
        cout << "Number of questions: "; cin >> questionCount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Section structure: "; getline(cin, sectionStructure);
        cout << "Unit coverage (example: U1,U2): "; getline(cin, unitCoverage);
        cout << "Difficulty distribution (example: Easy 2, Medium 2): "; getline(cin, difficultyDistribution);
        return validateBlueprint();
    }
    bool validateBlueprint() const {
        return !blueprintID.empty() && totalMarks > 0 && duration > 0 && questionCount > 0;
    }
};

class QuestionPaper {
public:
    string paperID, subjectCode, blueprintID, dateCreated, status;
    vector<string> selectedQuestionIDs;
    int totalMarks;
    QuestionPaper() { totalMarks = 0; status = "Draft"; }
    void generatePaper() { cout << "Paper generated.\n"; }
    void reviewPaper() { cout << "Review the selected questions before finalizing.\n"; }
    void finalizePaper() { status = "Finalized"; }
    void savePaper() { cout << "Paper saved.\n"; }
};

class ExaminationSchedule {
public:
    string scheduleID, examDate, examTime, venue, subjectCode, paperID;
    void scheduleExam() { cout << "Examination scheduled.\n"; }
    void viewSchedule() const {
        cout << scheduleID << " | " << examDate << " | " << examTime << " | "
             << venue << " | " << subjectCode << " | " << paperID << "\n";
    }
    void generateReport() const { viewSchedule(); }
};

class Report {
public:
    string reportID, reportType, details;
    string generatedOn;
    void generateReport() { cout << "Report generated.\n"; }
    void exportReport() const {
        ofstream file("report.txt");
        file << reportID << "\n" << reportType << "\n" << generatedOn << "\n" << details;
        file.close();
        cout << "Report exported to report.txt\n";
    }
    void viewReport() const { cout << details << "\n"; }
};

class User {
public:
    string userID, name, role;
    virtual void showRole() const { cout << "User\n"; }
    virtual ~User() {}
    void login() { cout << "Login successful.\n"; }
    void logout() { cout << "Logged out.\n"; }
};
class Faculty : public User {
public:
    void showRole() const override { cout << "Faculty: manages questions and prepares papers.\n"; }
};
class ExamCoordinator : public User {
public:
    void showRole() const override { cout << "Exam Coordinator: manages subjects and schedules exams.\n"; }
};

// Function template used to display records from a collection.
template <class T>
void showCount(const vector<T> &items, string label) {
    cout << label << " count: " << items.size() << "\n";
}

// Function pointer used to filter questions by difficulty.
bool isEasy(const Question &q) { return q.difficulty == "Easy" && q.active; }
bool isMedium(const Question &q) { return q.difficulty == "Medium" && q.active; }
bool isHard(const Question &q) { return q.difficulty == "Hard" && q.active; }

class ExamManager{
private:
    vector<Subject> subjects;
    vector<Unit> units;
    vector<Question> questions;
    vector<Blueprint> blueprints;
    vector<QuestionPaper> papers;
    vector<ExaminationSchedule> schedules;
    vector<Report> reports;

    int findSubject(string id) const {
        for (int i = 0; i < (int)subjects.size(); i++) if (subjects[i].subjectCode == id) return i;
        return -1;
    }
    int findQuestion(string id) const {
        for (int i = 0; i < (int)questions.size(); i++) if (questions[i].questionID == id) return i;
        return -1;
    }
    int findBlueprint(string id) const {
        for (int i = 0; i < (int)blueprints.size(); i++) if (blueprints[i].blueprintID == id) return i;
        return -1;
    }
    int findPaper(string id) const {
        for (int i = 0; i < (int)papers.size(); i++) if (papers[i].paperID == id) return i;
        return -1;
    }

    // Recursive operation: count active questions using the project data.
    int countActiveRecursive(int index) const {
        if (index >= (int)questions.size()) return 0;
        return (questions[index].active ? 1 : 0) + countActiveRecursive(index + 1);
    }

public:
    void addSubject() {
        Subject s;
        cout << "Subject code: "; cin >> s.subjectCode;
        if (s.subjectCode.empty() || findSubject(s.subjectCode) != -1) throw runtime_error("Subject code is blank or already exists.");
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Subject title: "; getline(cin, s.title);
        cout << "Semester: "; cin >> s.semester;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Course outcomes: "; getline(cin, s.courseOutcomes);
        if (s.title.empty() || s.semester < 1 || s.semester > 8 || s.courseOutcomes.empty()) throw runtime_error("Enter valid mandatory subject details.");
        int n;
        cout << "Number of units: "; cin >> n;
        if (n < 1 || n > 10) throw runtime_error("Unit count must be between 1 and 10.");
        for (int i = 0; i < n; i++) {
            string id, name;
            cout << "Unit " << i + 1 << " ID: "; cin >> id;
            if (id.empty()) throw runtime_error("Unit ID cannot be blank.");
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Unit name: "; getline(cin, name);
            if (name.empty()) throw runtime_error("Unit name cannot be blank.");
            s.addUnit(id, name);
            units.push_back(Unit(id, name, s.subjectCode));
        }
        subjects.push_back(s);
        cout << "Subject added successfully.\n";
    }

    void viewSubjects() const {
        if (subjects.empty()) { cout << "No subjects found.\n"; return; }
        for (const Subject &s : subjects) { s.display(); cout << "----------------\n"; }
    }

    void addQuestion() {
        Question q;
        cout << "Question ID: "; cin >> q.questionID;
        if (q.questionID.empty() || findQuestion(q.questionID) != -1) throw runtime_error("Question ID is blank or already exists.");
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Question text: "; getline(cin, q.questionText);
        cout << "Question type: "; getline(cin, q.questionType);
        cout << "Marks: "; cin >> q.marks;
        if (q.marks <= 0 || q.marks > 100) throw runtime_error("Marks must be between 1 and 100.");
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Difficulty (Easy/Medium/Hard): "; getline(cin, q.difficulty);
        if (q.difficulty != "Easy" && q.difficulty != "Medium" && q.difficulty != "Hard") throw runtime_error("Invalid difficulty.");
        cout << "Unit ID: "; getline(cin, q.unitID);
        bool unitFound = false;
        for (const Unit &u : units) if (u.unitID == q.unitID) unitFound = true;
        if (!unitFound) throw runtime_error("Unit ID does not exist. Add the subject and unit first.");
        cout << "Course outcome: "; getline(cin, q.outcome);
        cout << "Model answer/reference notes: "; getline(cin, q.modelAnswer);
        if (q.questionText.empty() || q.questionType.empty() || q.outcome.empty() || q.modelAnswer.empty()) throw runtime_error("Mandatory question fields cannot be blank.");
        questions.push_back(q);
        cout << "Question added successfully.\n";
    }

    void searchQuestion() const {
        string id; cout << "Enter question ID: "; cin >> id;
        for (const Question &q : questions) if (q.questionID == id) { q.display(); return; }
        cout << "Question not found.\n";
    }

    void editQuestion() {
        string id; cout << "Enter question ID to edit: "; cin >> id;
        int i = findQuestion(id);
        if (i == -1) { cout << "Question not found.\n"; return; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter new question text: "; getline(cin, questions[i].questionText);
        cout << "Enter new model answer: "; getline(cin, questions[i].modelAnswer);
        if (questions[i].questionText.empty() || questions[i].modelAnswer.empty()) throw runtime_error("Fields cannot be blank.");
        cout << "Question updated.\n";
    }

    void deactivateQuestion() {
        string id; cout << "Enter question ID: "; cin >> id;
        int i = findQuestion(id);
        if (i == -1) { cout << "Question not found.\n"; return; }
        if (!questions[i].active) { cout << "Question is already inactive.\n"; return; }
        questions[i].active = false;
        cout << "Question deactivated.\n";
    }

    void filterQuestions() const {
        int choice;
        cout << "1.Easy  2.Medium  3.Hard\nChoose: "; cin >> choice;
        bool (*filterFunction)(const Question &) = nullptr;
        if (choice == 1) filterFunction = isEasy;
        else if (choice == 2) filterFunction = isMedium;
        else if (choice == 3) filterFunction = isHard;
        else { cout << "Invalid filter.\n"; return; }
        int count = 0;
        for (const Question &q : questions) if (filterFunction(q)) { q.display(); count++; }
        if (count == 0) cout << "No matching questions.\n";
    }

    void sortQuestions() {
        sort(questions.begin(), questions.end(), [](const Question &a, const Question &b) { return a.questionID < b.questionID; });
        cout << "Questions sorted by ID.\n";
        for (const Question &q : questions) cout << q.questionID << " - " << q.questionText << "\n";
    }

    void configureBlueprint() {
        Blueprint b;
        if (!b.configureBlueprint()) throw runtime_error("Invalid blueprint totals or details.");
        if (findBlueprint(b.blueprintID) != -1) throw runtime_error("Blueprint ID already exists.");
        blueprints.push_back(b);
        cout << "Blueprint configured and validated.\n";
    }

    void generateQuestionPaper() {
        if (questions.empty() || blueprints.empty()) throw runtime_error("Add questions and configure a blueprint first.");
        QuestionPaper p;
        cout << "Paper ID: "; cin >> p.paperID;
        if (p.paperID.empty() || findPaper(p.paperID) != -1) throw runtime_error("Paper ID is blank or already exists.");
        cout << "Subject code: "; cin >> p.subjectCode;
        if (findSubject(p.subjectCode) == -1) throw runtime_error("Unknown subject code.");
        cout << "Blueprint ID: "; cin >> p.blueprintID;
        int bi = findBlueprint(p.blueprintID);
        if (bi == -1) throw runtime_error("Unknown blueprint ID.");
        p.totalMarks = 0;
        vector<int> used;
        for (int i = 0; i < (int)questions.size() && (int)p.selectedQuestionIDs.size() < blueprints[bi].questionCount; i++) {
            if (questions[i].active && p.totalMarks + questions[i].marks <= blueprints[bi].totalMarks) {
                p.selectedQuestionIDs.push_back(questions[i].questionID);
                p.totalMarks += questions[i].marks;
                used.push_back(i);
            }
        }
        if (p.selectedQuestionIDs.empty()) throw runtime_error("No eligible questions available.");
        cout << "Selected questions:\n";
        for (string id : p.selectedQuestionIDs) cout << id << "\n";
        p.reviewPaper();
        int choice;
        cout << "1.Finalize paper  2.Keep as draft: "; cin >> choice;
        if (choice == 1) p.finalizePaper();
        else if (choice != 2) throw runtime_error("Invalid paper status choice.");
        p.generatePaper(); p.savePaper();
        papers.push_back(p);
        cout << "Paper total: " << p.totalMarks << " / " << blueprints[bi].totalMarks << " marks. Status: " << p.status << "\n";
    }
void scheduleExamination() {
        ExaminationSchedule e;
        cout << "Schedule ID: "; cin >> e.scheduleID;
        for (const ExaminationSchedule &old : schedules) if (old.scheduleID == e.scheduleID) throw runtime_error("Schedule ID already exists.");
        cout << "Exam date (DD-MM-YYYY): "; cin >> e.examDate;
        cout << "Exam time: "; cin >> e.examTime;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Venue: "; getline(cin, e.venue);
        cout << "Subject code: "; cin >> e.subjectCode;
        if (findSubject(e.subjectCode) == -1) throw runtime_error("Unknown subject code.");
        cout << "Paper ID: "; cin >> e.paperID;
        int pi = findPaper(e.paperID);
        if (pi == -1 || papers[pi].status != "Finalized") throw runtime_error("Paper not found or not finalized.");
        if (e.examDate.empty() || e.examTime.empty() || e.venue.empty()) throw runtime_error("Schedule fields cannot be blank.");
        e.scheduleExam(); schedules.push_back(e);
    }

    void viewSchedules() const {
        if (schedules.empty()) { cout << "No examination schedules found.\n"; return; }
        for (const ExaminationSchedule &e : schedules) e.viewSchedule();
    }

    void generateReports() {
        Report r;
        r.reportID = "R" + to_string(reports.size() + 1);
        r.reportType = "Project Summary";
        r.generatedOn = "Current session";
        r.details = "EXAMINATION QUESTION BANK REPORT\n";
        r.details += "Subjects: " + to_string(subjects.size()) + "\n";
        r.details += "Units: " + to_string(units.size()) + "\n";
        r.details += "Questions: " + to_string(questions.size()) + "\n";
        r.details += "Active questions: " + to_string(countActiveRecursive(0)) + "\n";
        r.details += "Blueprints: " + to_string(blueprints.size()) + "\n";
        r.details += "Question papers: " + to_string(papers.size()) + "\n";
        r.details += "Schedules: " + to_string(schedules.size()) + "\n";
        if (subjects.empty() && questions.empty() && papers.empty() && schedules.empty())
            r.details += "No records available.\n";
        r.generateReport(); r.viewReport(); r.exportReport(); reports.push_back(r);
    }

    void showSummary() const {
        showCount(subjects, "Subjects"); showCount(units, "Units");
        showCount(questions, "Questions"); showCount(blueprints, "Blueprints");
        showCount(papers, "Papers"); showCount(schedules, "Schedules");
    }

    // Text persistence: saves and restores all main project records.
    void saveText() const {
        ofstream f("exam_data.txt");
        if (!f) throw runtime_error("Unable to open text file for writing.");
        f << subjects.size() << "\n";
        for (const Subject &s : subjects) {
            f << s.subjectCode << "\n" << s.title << "\n" << s.semester << "\n" << s.courseOutcomes << "\n" << s.unitIDs.size() << "\n";
            for (int i = 0; i < (int)s.unitIDs.size(); i++) f << s.unitIDs[i] << "\n" << s.unitNames[i] << "\n";
        }
        f << questions.size() << "\n";
        for (const Question &q : questions)
            f << q.questionID << "\n" << q.questionText << "\n" << q.questionType << "\n" << q.marks << "\n" << q.difficulty << "\n" << q.unitID << "\n" << q.outcome << "\n" << q.modelAnswer << "\n" << q.active << "\n";
        f << blueprints.size() << "\n";
        for (const Blueprint &b : blueprints)
            f << b.blueprintID << "\n" << b.totalMarks << "\n" << b.duration << "\n" << b.questionCount << "\n" << b.sectionStructure << "\n" << b.unitCoverage << "\n" << b.difficultyDistribution << "\n";
        f << papers.size() << "\n";
        for (const QuestionPaper &p : papers) {
            f << p.paperID << "\n" << p.subjectCode << "\n" << p.blueprintID << "\n" << p.dateCreated << "\n" << p.status << "\n" << p.totalMarks << "\n" << p.selectedQuestionIDs.size() << "\n";
            for (string id : p.selectedQuestionIDs) f << id << "\n";
        }
        f << schedules.size() << "\n";
        for (const ExaminationSchedule &e : schedules)
            f << e.scheduleID << "\n" << e.examDate << "\n" << e.examTime << "\n" << e.venue << "\n" << e.subjectCode << "\n" << e.paperID << "\n";
        f.close();
        if (!f) throw runtime_error("Error while writing text file.");
        cout << "All records saved in exam_data.txt\n";
    }

    void loadText() {
        ifstream f("exam_data.txt");
        if (!f) { cout << "No saved text file found. Starting with empty data.\n"; return; }
        subjects.clear(); units.clear(); questions.clear(); blueprints.clear(); papers.clear(); schedules.clear();
        int n;
        if (!(f >> n) || n < 0 || n > 1000) throw runtime_error("Invalid subject data file.");
        f.ignore(numeric_limits<streamsize>::max(), '\n');
        for (int i = 0; i < n; i++) {
            Subject s; getline(f, s.subjectCode); getline(f, s.title); f >> s.semester; f.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(f, s.courseOutcomes); int count; f >> count; f.ignore(numeric_limits<streamsize>::max(), '\n');
            if (count < 0 || count > 20) throw runtime_error("Invalid unit count in file.");
            for (int j = 0; j < count; j++) { string id, name; getline(f, id); getline(f, name); s.addUnit(id, name); units.push_back(Unit(id, name, s.subjectCode)); }
            subjects.push_back(s);
        }
        if (!(f >> n) || n < 0 || n > 10000) throw runtime_error("Invalid question data file.");
        f.ignore(numeric_limits<streamsize>::max(), '\n');
        for (int i = 0; i < n; i++) {
            Question q; getline(f, q.questionID); getline(f, q.questionText); getline(f, q.questionType); f >> q.marks; f.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(f, q.difficulty); getline(f, q.unitID); getline(f, q.outcome); getline(f, q.modelAnswer); f >> q.active; f.ignore(numeric_limits<streamsize>::max(), '\n'); questions.push_back(q);
        }
        if (!(f >> n) || n < 0 || n > 1000) throw runtime_error("Invalid blueprint data file.");
        f.ignore(numeric_limits<streamsize>::max(), '\n');
        for (int i = 0; i < n; i++) { Blueprint b; getline(f, b.blueprintID); f >> b.totalMarks >> b.duration >> b.questionCount; f.ignore(numeric_limits<streamsize>::max(), '\n'); getline(f, b.sectionStructure); getline(f, b.unitCoverage); getline(f, b.difficultyDistribution); blueprints.push_back(b); }
        if (!(f >> n) || n < 0 || n > 1000) throw runtime_error("Invalid paper data file.");
        f.ignore(numeric_limits<streamsize>::max(), '\n');
        for (int i = 0; i < n; i++) { QuestionPaper p; getline(f, p.paperID); getline(f, p.subjectCode); getline(f, p.blueprintID); getline(f, p.dateCreated); getline(f, p.status); f >> p.totalMarks; int count; f >> count; f.ignore(numeric_limits<streamsize>::max(), '\n'); for (int j = 0; j < count; j++) { string id; getline(f, id); p.selectedQuestionIDs.push_back(id); } papers.push_back(p); }
        if (!(f >> n) || n < 0 || n > 1000) throw runtime_error("Invalid schedule data file.");
        f.ignore(numeric_limits<streamsize>::max(), '\n');
        for (int i = 0; i < n; i++) { ExaminationSchedule e; getline(f, e.scheduleID); getline(f, e.examDate); getline(f, e.examTime); getline(f, e.venue); getline(f, e.subjectCode); getline(f, e.paperID); schedules.push_back(e); }
        cout << "Saved records restored successfully.\n";
    }

    // Binary persistence for question records, written field by field.
    void saveBinary() const {
        ofstream f("questions.dat", ios::binary);
        if (!f) throw runtime_error("Unable to open binary file for writing.");
        int n = (int)questions.size(); f.write((char*)&n, sizeof(n));
        for (const Question &q : questions) {
            auto writeString = [&f](const string &s) { int len = (int)s.size(); f.write((char*)&len, sizeof(len)); f.write(s.c_str(), len); };
            writeString(q.questionID); writeString(q.questionText); writeString(q.questionType);
            f.write((char*)&q.marks, sizeof(q.marks)); writeString(q.difficulty); writeString(q.unitID);
            writeString(q.outcome); writeString(q.modelAnswer); f.write((char*)&q.active, sizeof(q.active));
        }
        f.close(); if (!f) throw runtime_error("Binary file writing failed.");
        cout << "Question records saved in questions.dat\n";
    }
    void loadBinary() {
        ifstream f("questions.dat", ios::binary);
        if (!f) { cout << "Binary file not found.\n"; return; }
        int n; f.read((char*)&n, sizeof(n));
        if (!f || n < 0 || n > 10000) throw runtime_error("Invalid binary file.");
        vector<Question> restored;
        for (int i = 0; i < n; i++) {
            Question q;
            auto readString = [&f]() { int len; f.read((char*)&len, sizeof(len)); if (!f || len < 0 || len > 100000) throw runtime_error("Invalid string in binary file."); string s(len, '\0'); f.read(&s[0], len); if (!f) throw runtime_error("Binary file is incomplete."); return s; };
            q.questionID = readString(); q.questionText = readString(); q.questionType = readString();
            f.read((char*)&q.marks, sizeof(q.marks)); q.difficulty = readString(); q.unitID = readString();
            q.outcome = readString(); q.modelAnswer = readString(); f.read((char*)&q.active, sizeof(q.active));
            if (!f) throw runtime_error("Binary file is incomplete.");
            restored.push_back(q);
        }
        questions = restored;
        cout << "Question records restored from binary file.\n";
    }
};
