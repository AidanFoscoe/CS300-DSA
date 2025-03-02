#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

class Courses {
public:
	string courseCode;
	string courseTitle;
	vector<string> prereqs;

	Courses(string code, string title, vector<string> prerequisites)
		: courseCode(code), courseTitle(title), prereqs(prerequisites) {}

	//display information for course
	void courseInfo() const {
		cout << "Course: " << courseCode << " - " << courseTitle << endl;
		if (prereqs.empty()) {
			cout << "No prerequisites." << endl;
		}
		else {
			cout << "Prerequisites: ";
			for (const auto& prerequisite : prereqs) {
				cout << prerequisite << " ";

			}
			cout << endl;
		}
	}
};

//read course data from file
bool loadCourseFile(const string& filename, vector<Courses>& coursesList) {
	ifstream file(filename);
	if (!file.is_open()) {
		cout << "Can not open file." << endl;
		return false;
	}

	string line;
	while (getline(file, line)) {
		stringstream ss(line);
		string code, title, prerequisite;
		vector<string> prerequisites;

		//get name and code
		getline(ss, code, ',');
		getline(ss, title, ',');

		//get prereqs
		while (getline(ss, prerequisite, ',')) {
			prerequisites.push_back(prerequisite);
		}

		//add to course list
		coursesList.emplace_back(code, title, prerequisites);
	}

	file.close();
	return true;
}

//display in sorted order
void displaySort(const vector<Courses>& coursesList) {
	vector<Courses> sortedCourses = coursesList;

	//sort using course code
	sort(sortedCourses.begin(), sortedCourses.end(), [](const Courses& first, const Courses& second) {
		return first.courseCode < second.courseCode;
	});

	cout << "\nSorted List:\n";
	for (const auto& course : sortedCourses) {
		cout << course.courseCode << " - " << course.courseTitle << endl;
	}
}

//display the details of a course
void displayDetails(const vector<Courses>& coursesList, const string& courseCode) {
	for (const auto& course : coursesList) {
		if (course.courseCode == courseCode) {
			course.courseInfo();
			return;
		}
	}
	cout << "Course not found." << endl;
}

int main() {
	vector<Courses> coursesList;
	bool loadedData = false;

	while (true) {
		//display menu
		cout << "\nMain Menu\n";
		cout << "1. Load course data" << endl;
		cout << "2. Display sorted course list" << endl;
		cout << "3. View course details" << endl;
		cout << "9. Exit" << endl;
		cout << "Choose an option: ";

		int userInput;
		cin >> userInput;
		cin.ignore();

		switch (userInput) {
			case 1: {
				//load data from file
				string filepath;
				cout << "Enter the file name to load data from: ";
				getline(cin, filepath);

				if (loadCourseFile(filepath, coursesList)) {
					cout << "Data loaded successfully." << endl;
					loadedData = true;
				}
				break;
			}
			case 2: {
				//display sorted list
				if (!loadedData) {
					cout << "Data not loaded." << endl;
				}
				else {
					displaySort(coursesList);
				}
				break;
			}
			case 3: {
				//view details of a course
				if (!loadedData) {
					cout << "Data not loaded." << endl;
				}
				else {
					string courseCode;
					cout << "Enter course code: ";
					getline(cin, courseCode);
					displayDetails(coursesList, courseCode);
				}
				break;
			}
			case 9: {
				//exit program
				cout << "Goodbye!" << endl;
				return 0;
			}
			default:
				cout << "Invalid input." << endl;
		}
	}
	return 0;
}