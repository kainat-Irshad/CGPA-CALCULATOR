#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <cctype>
#include <algorithm>

using namespace std;

struct Course
{
    string name;
    string grade;
    double gradePoints;
    int creditHours;
    double qualityPoints;
};

struct Semester
{
    string label;
    vector<Course> courses;
    double gpa;
    int totalCredits;
    double totalQualityPoints;
};

double letterToPoints(const string &grade)
{
    if (grade == "A+" || grade == "A")
        return 4.0;
    if (grade == "A-")
        return 3.7;
    if (grade == "B+")
        return 3.3;
    if (grade == "B")
        return 3.0;
    if (grade == "B-")
        return 2.7;
    if (grade == "C+")
        return 2.3;
    if (grade == "C")
        return 2.0;
    if (grade == "C-")
        return 1.7;
    if (grade == "D+")
        return 1.3;
    if (grade == "D")
        return 1.0;
    if (grade == "F")
        return 0.0;

    return -1.0;
}

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getPositiveInt(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value > 0)
        {
            clearInput();
            return value;
        }
        cout << "  [!] Enter a valid positive integer.\n";
        clearInput();
    }
}

void printDivider(char ch = '-', int width = 60)
{
    cout << string(width, ch) << "\n";
}

void printHeader()
{
    printDivider('=');
    cout << setw(40) << "CGPA CALCULATOR\n";
    printDivider('=');
}

void printGradeScale()
{
    cout << "\nGrade Scale (4.0 System)\n";
    printDivider('-', 40);
    cout << "A/A+ = 4.0   A- = 3.7   B+ = 3.3\n";
    cout << "B    = 3.0   B- = 2.7   C+ = 2.3\n";
    cout << "C    = 2.0   C- = 1.7   D+ = 1.3\n";
    cout << "D    = 1.0   F  = 0.0\n";
    printDivider('-', 40);
}

Semester inputSemester(int semIndex)
{
    Semester sem;
    sem.totalCredits = 0;
    sem.totalQualityPoints = 0.0;

    printDivider('=');
    cout << "SEMESTER " << semIndex << "\n";
    printDivider('=');

    int numCourses = getPositiveInt("Number of courses: ");

    for (int i = 1; i <= numCourses; i++)
    {
        Course c;

        cout << "\nCourse " << i << " name: ";
        clearInput();
        getline(cin, c.name);

        if (c.name.empty())
            c.name = "Course " + to_string(i);

        while (true)
        {
            cout << "Grade (A, B+, C- etc): ";
            cin >> c.grade;

            transform(c.grade.begin(), c.grade.end(), c.grade.begin(), ::toupper);

            c.gradePoints = letterToPoints(c.grade);

            if (c.gradePoints >= 0)
                break;

            cout << "Invalid grade!\n";
        }

        c.creditHours = getPositiveInt("Credit hours: ");
        c.qualityPoints = c.gradePoints * c.creditHours;

        sem.courses.push_back(c);
        sem.totalCredits += c.creditHours;
        sem.totalQualityPoints += c.qualityPoints;
    }

    sem.gpa = (sem.totalCredits > 0)
                  ? sem.totalQualityPoints / sem.totalCredits
                  : 0.0;

    return sem;
}

void printSemesterReport(const Semester &sem, int index)
{
    printDivider('=');
    cout << "SEMESTER " << index << " REPORT\n";
    printDivider('=');

    cout << left
         << setw(20) << "Course"
         << setw(10) << "Grade"
         << setw(10) << "Credits"
         << setw(12) << "QP"
         << "\n";

    printDivider('-');

    for (auto &c : sem.courses)
    {
        cout << left
             << setw(20) << c.name
             << setw(10) << c.grade
             << setw(10) << c.creditHours
             << setw(12) << fixed << setprecision(2) << c.qualityPoints
             << "\n";
    }

    printDivider('-');

    cout << "Total Credits: " << sem.totalCredits << "\n";
    cout << "GPA: " << fixed << setprecision(2) << sem.gpa << "\n";
}

void printCGPA(const vector<Semester> &semesters)
{
    double totalQP = 0;
    int totalCredits = 0;

    printDivider('=');
    cout << "CGPA SUMMARY\n";
    printDivider('=');

    for (size_t i = 0; i < semesters.size(); i++)
    {
        totalQP += semesters[i].totalQualityPoints;
        totalCredits += semesters[i].totalCredits;

        cout << "Semester " << i + 1
             << " GPA: " << semesters[i].gpa << "\n";
    }

    double cgpa = (totalCredits > 0) ? totalQP / totalCredits : 0.0;

    printDivider('=');
    cout << "FINAL CGPA: " << fixed << setprecision(2) << cgpa << " / 4.00\n";

    string result;
    if (cgpa >= 3.7)
        result = "Excellent";
    else if (cgpa >= 3.3)
        result = "Very Good";
    else if (cgpa >= 3.0)
        result = "Good";
    else if (cgpa >= 2.0)
        result = "Satisfactory";
    else
        result = "Poor";

    cout << "Result: " << result << "\n";
    printDivider('=');
}

int main()
{
    printHeader();
    printGradeScale();

    int numSemesters = getPositiveInt("Enter number of semesters: ");

    vector<Semester> semesters;

    for (int i = 1; i <= numSemesters; i++)
    {
        Semester s = inputSemester(i);
        printSemesterReport(s, i);
        semesters.push_back(s);
    }

    printCGPA(semesters);

    cout << "\nThank you for using CGPA Calculator!\n";

    return 0;
}