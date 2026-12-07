
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iomanip>
using namespace std;

// ================= BASE CLASS =================

class Application {
protected:
    int id;
    string name;
    double marks;
    int projects;
    double interviewRating;
    double totalScore;

public:
    Application(int i, string n, double m, int p, double r) {
        id = i;
        name = n;
        marks = m;
        projects = p;
        interviewRating = r;
        totalScore = 0;
    }

    virtual double score() = 0;

    virtual string getType() {
        return "Application";
    }

    int getId() {
        return id;
    }

    string getName() {
        return name;
    }

    double getTotalScore() {
        return totalScore;
    }

    virtual void display() {
        cout << left << setw(10) << id
             << setw(20) << name
             << setw(15) << getType()
             << fixed << setprecision(2)
             << totalScore << endl;
    }

    virtual ~Application() {}
};

// ================= TECHNICAL APPLICATION =================

class TechnicalApplication : public Application {
public:
    TechnicalApplication(int i, string n, double m,
                         int p, double r)
        : Application(i, n, m, p, r) {}

    double score() override {
        totalScore = marks * 0.30 +
                     projects * 10 * 0.40 +
                     interviewRating * 10 * 0.30;

        return totalScore;
    }

    string getType() override {
        return "Technical";
    }
};

// ================= RESEARCH APPLICATION =================

class ResearchApplication : public Application {
public:
    ResearchApplication(int i, string n, double m,
                        int p, double r)
        : Application(i, n, m, p, r) {}

    double score() override {
        totalScore = marks * 0.40 +
                     projects * 10 * 0.40 +
                     interviewRating * 10 * 0.20;

        return totalScore;
    }

    string getType() override {
        return "Research";
    }
};

// ================= INDUSTRY APPLICATION =================

class IndustryApplication : public Application {
public:
    IndustryApplication(int i, string n, double m,
                        int p, double r)
        : Application(i, n, m, p, r) {}

    double score() override {
        totalScore = marks * 0.30 +
                     projects * 10 * 0.20 +
                     interviewRating * 10 * 0.50;

        return totalScore;
    }

    string getType() override {
        return "Industry";
    }
};

// ================= INTERNSHIP CELL =================

class InternshipCell {
private:
    Application* applications[100];
    int count;

public:
    InternshipCell() {
        count = 0;
    }

    // Add application
    void addApplication(Application* app) {
        if (count < 100) {
            applications[count++] = app;
        }
    }

    // Calculate scores
    void processApplications() {
        for (int i = 0; i < count; i++) {
            applications[i]->score();
        }
    }

    // Display all applications
    void printAllApplications() {
        cout << "\n========== ALL APPLICATIONS ==========\n";

        cout << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Type"
             << "Score\n";

        for (int i = 0; i < count; i++) {
            applications[i]->display();
        }
    }

    // Display ranked shortlist by type
    void printShortlist(string type = "All") {
        Application* sorted[100];
        int n = 0;

        for (int i = 0; i < count; i++) {
            if (type == "All" ||
                applications[i]->getType() == type) {
                sorted[n++] = applications[i];
            }
        }

        // Sort in descending order
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                if (sorted[i]->getTotalScore() <
                    sorted[j]->getTotalScore()) {
                    swap(sorted[i], sorted[j]);
                }
            }
        }

        cout << "\n========== RANKED SHORTLIST ==========\n";

        cout << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Type"
             << "Score\n";

        if (n == 0) {
            cout << "No applications found!\n";
        }

        for (int i = 0; i < n; i++) {
            cout << left << setw(10) << sorted[i]->getId()
                 << setw(20) << sorted[i]->getName()
                 << setw(15) << sorted[i]->getType()
                 << fixed << setprecision(2)
                 << sorted[i]->getTotalScore() << endl;
        }
    }

    // Display shortlisted students (score >= 70)
    void printSelectedStudents() {
        Application* selected[100];
        int n = 0;

        for (int i = 0; i < count; i++) {
            if (applications[i]->getTotalScore() >= 70) {
                selected[n++] = applications[i];
            }
        }

        // Sort shortlisted students
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                if (selected[i]->getTotalScore() <
                    selected[j]->getTotalScore()) {
                    swap(selected[i], selected[j]);
                }
            }
        }

        cout << "\n============================================\n";
        cout << "          SHORTLISTED STUDENTS LIST\n";
        cout << "============================================\n";

        cout << left << setw(8) << "Rank"
             << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Type"
             << "Score\n";

        if (n == 0) {
            cout << "No students shortlisted!\n";
        }

        for (int i = 0; i < n; i++) {
            cout << left << setw(8) << i + 1
                 << setw(10) << selected[i]->getId()
                 << setw(20) << selected[i]->getName()
                 << setw(15) << selected[i]->getType()
                 << fixed << setprecision(2)
                 << selected[i]->getTotalScore()
                 << endl;
        }

        cout << "============================================\n";
        cout << "Total Shortlisted Students: " << n << endl;
    }

    // Save applications to file
    void saveToFile() {
        ofstream file("applications.txt");

        if (!file) {
            cout << "Error opening file!\n";
            return;
        }

        file << "========== APPLICATION RECORDS ==========\n";

        file << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Type"
             << "Score\n";

        for (int i = 0; i < count; i++) {
            file << left << setw(10) << applications[i]->getId()
                 << setw(20) << applications[i]->getName()
                 << setw(15) << applications[i]->getType()
                 << fixed << setprecision(2)
                 << applications[i]->getTotalScore()
                 << endl;
        }

        file.close();

        cout << "\nApplications saved successfully in applications.txt!\n";
    }

    // Destructor
    ~InternshipCell() {
        for (int i = 0; i < count; i++) {
            delete applications[i];
        }
    }
};

// ================= MAIN FUNCTION =================

int main() {

    InternshipCell cell;

    int n;

    cout << "\n============================================\n";
    cout << "     STUDENT INTERNSHIP APPLICATION TRACKER\n";
    cout << "============================================\n";

    cout << "\nEnter number of applicants (1-100): ";
    cin >> n;

    if (n < 1 || n > 100) {
        cout << "Invalid number of applicants!\n";
        return 0;
    }

    // Taking input from user
    for (int i = 0; i < n; i++) {

        int id, projects, choice;
        string name;
        double marks, rating;

        cout << "\n----------- APPLICANT " << i + 1
             << " -----------\n";

        cout << "Enter Applicant ID: ";
        cin >> id;

        cout << "Enter Applicant Name: ";
        cin >> ws;
        getline(cin, name);

        cout << "Enter Marks (out of 100): ";
        cin >> marks;

        cout << "Enter Number of Projects: ";
        cin >> projects;

        cout << "Enter Interview Rating (out of 10): ";
        cin >> rating;

        if (marks < 0 || marks > 100 ||
            projects < 0 || rating < 0 || rating > 10) {
            cout << "Invalid details! Applicant skipped.\n";
            continue;
        }

        cout << "\nSelect Application Type:\n";
        cout << "1. Technical Application\n";
        cout << "2. Research Application\n";
        cout << "3. Industry Application\n";

        cout << "Enter choice: ";
        cin >> choice;

        Application* app = nullptr;

        switch (choice) {

            case 1:
                app = new TechnicalApplication(
                    id, name, marks, projects, rating);
                break;

            case 2:
                app = new ResearchApplication(
                    id, name, marks, projects, rating);
                break;

            case 3:
                app = new IndustryApplication(
                    id, name, marks, projects, rating);
                break;

            default:
                cout << "Invalid application type! Applicant skipped.\n";
                continue;
        }

        cell.addApplication(app);
    }

    // Calculate application scores
    cell.processApplications();

    int option;

    // Menu-driven program
    do {

        cout << "\n============================================\n";
        cout << "              INTERNSHIP CELL MENU\n";
        cout << "============================================\n";

        cout << "1. Display all applications\n";
        cout << "2. Technical shortlist\n";
        cout << "3. Research shortlist\n";
        cout << "4. Industry shortlist\n";
        cout << "5. Overall ranked shortlist\n";
        cout << "6. Display shortlisted students\n";
        cout << "7. Save applications to file\n";
        cout << "8. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> option;

        switch (option) {

            case 1:
                cell.printAllApplications();
                break;

            case 2:
                cell.printShortlist("Technical");
                break;

            case 3:
                cell.printShortlist("Research");
                break;

            case 4:
                cell.printShortlist("Industry");
                break;

            case 5:
                cell.printShortlist("All");
                break;

            case 6:
                cell.printSelectedStudents();
                break;

            case 7:
                cell.saveToFile();
                break;

            case 8:
                cout << "\nThank you for using the tracker!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (option != 8);

    return 0;
}
