#include <iostream>
#include <vector>
#include <numeric> // For accumulate
#include <iomanip> // For setprecision
using namespace std;

// Function to convert grade (letter) to grade points
float gradeToPoint(char grade) {
    grade = toupper(grade); // convert lowercase to uppercase
    switch (grade) {
        case 'A': return 10.0;
        case 'B': return 8.0;
        case 'C': return 6.0;
        case 'D': return 4.0;
        case 'F': return 0.0;
        default: return -1; // invalid grade
    }
}

// Function to calculate semester GPA
float calculateGPA(vector<char>& grades, vector<int>& credits) {
    float totalPoints = 0;
    int totalCredits = 0;
    for (size_t i = 0; i < grades.size(); i++) {
        float points = gradeToPoint(grades[i]);
        if (points < 0) {
            cout << "Invalid grade detected. Exiting.\n";
            return -1;
        }
        totalPoints += points * credits[i];
        totalCredits += credits[i];
    }
    return totalCredits == 0 ? 0 : totalPoints / totalCredits;
}

int main() {
    int numCourses;
    cout << "Enter number of courses: ";
    cin >> numCourses;

    if(numCourses <= 0) {
        cout << "Number of courses must be positive.\n";
        return 1;
    }

    vector<char> grades(numCourses);
    vector<int> credits(numCourses);

    // Input grades and credit hours
    for (int i = 0; i < numCourses; i++) {
        cout << "Enter grade for course " << i + 1 << " (A/B/C/D/F): ";
        cin >> grades[i];
        cout << "Enter credit hours for course " << i + 1 << ": ";
        cin >> credits[i];
        if(credits[i] <= 0) {
            cout << "Credit hours must be positive.\n";
            return 1;
        }
    }

    // Display individual course grades
    cout << "\nCourse-wise Grades and Credit Hours:\n";
    for (int i = 0; i < numCourses; i++)
        cout << "Course " << i + 1 << ": Grade = " << grades[i] << ", Credits = " << credits[i] << "\n";

    // Calculate GPA
    float gpa = calculateGPA(grades, credits);
    if (gpa < 0) return 1;

    cout << fixed << setprecision(2);
    cout << "\nSemester GPA: " << gpa << "\n";

    // Calculate overall CGPA
    char choice;
    cout << "Do you want to calculate overall CGPA including previous semesters? (Y/N): ";
    cin >> choice;
    if (choice == 'Y' || choice == 'y') {
        float prevTotalCredits, prevGPA;
        cout << "Enter previous total credits: ";
        cin >> prevTotalCredits;
        cout << "Enter previous CGPA: ";
        cin >> prevGPA;

        int currentCredits = accumulate(credits.begin(), credits.end(), 0);
        float overallGPA = (prevGPA * prevTotalCredits + gpa * currentCredits) 
                            / (prevTotalCredits + currentCredits);
        cout << "Overall CGPA: " << overallGPA << "\n";
    }

    return 0;
}
