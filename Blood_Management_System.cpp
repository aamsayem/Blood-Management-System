#include <bits/stdc++.h>
using namespace std;

struct Donor {
    int id;
    string name;
    string bloodGroup;
    string contact;
    int age;
    string lastDonationDate;
};

class BloodBank {
private:
    vector<Donor> donors;
    int nextID = 1001;
    const string fileName = "donors.txt";

    void saveToFile() {
        ofstream outFile(fileName);
        for (const auto& donor : donors) {
            outFile << donor.id << "|" << donor.name << "|" << donor.bloodGroup << "|"
                    << donor.contact << "|" << donor.age << "|" << donor.lastDonationDate << "\n";
        }
        outFile.close();
    }

    void loadFromFile() {
        ifstream inFile(fileName);
        if (!inFile) {
            cerr << "Error: Could not open file " << fileName << endl;
            return;
        }

        string line;
        while (getline(inFile, line)) {
            stringstream ss(line);
            string idStr, name, bloodGroup, contact, ageStr, lastDonationDate;

            if (getline(ss, idStr, '|') &&
                getline(ss, name, '|') &&
                getline(ss, bloodGroup, '|') &&
                getline(ss, contact, '|') &&
                getline(ss, ageStr, '|') &&
                getline(ss, lastDonationDate)) {
                Donor donor;
                donor.id = stoi(idStr);
                donor.name = name;
                donor.bloodGroup = bloodGroup;
                donor.contact = contact;
                donor.age = stoi(ageStr);
                donor.lastDonationDate = lastDonationDate;

                donors.push_back(donor);
                nextID = max(nextID, donor.id + 1);
            }
        }

        inFile.close();
    }

    bool isAvailable(const string& lastDonationDate) {
        if (lastDonationDate.empty()) return true;

        int year, month, day;
        sscanf(lastDonationDate.c_str(), "%d-%d-%d", &year, &month, &day);

        time_t now = time(nullptr);
        tm* nowTm = localtime(&now);
        int currYear = nowTm->tm_year + 1900;
        int currMonth = nowTm->tm_mon + 1;
        int currDay = nowTm->tm_mday;

        month += 4;
        if (month > 12) {
            year += month / 12;
            month = month % 12;
        }

        if (year < currYear || (year == currYear && month < currMonth) ||
            (year == currYear && month == currMonth && day <= currDay)) {
            return true;
        }
        return false;
    }

public:
    BloodBank() {
        loadFromFile();
    }

    void addDonor() {
        Donor donor;
        donor.id = nextID++;
        cout << "Enter name: ";
        getline(cin, donor.name);
        cout << "Enter blood group: ";
        getline(cin, donor.bloodGroup);
        cout << "Enter contact: ";
        getline(cin, donor.contact);
        cout << "Enter age: ";
        cin >> donor.age;
        cin.ignore();
        cout << "Enter last donation date (YYYY-MM-DD) or leave blank: ";
        getline(cin, donor.lastDonationDate);
        donors.push_back(donor);
        saveToFile();
        cout << "Donor added successfully. ID: " << donor.id << "\n";
    }

    void displayAllDonors() {
        if (donors.empty()) {
            cout << "No donors available.\n";
            return;
        }
        cout << "\nList of all donors:\n";
        for (const auto& donor : donors) {
            cout << "ID: " << donor.id << ", Name: " << donor.name << ", Blood Group: " << donor.bloodGroup
                 << ", Contact: " << donor.contact << ", Age: " << donor.age
                 << ", Last Donation Date: " << donor.lastDonationDate
                 << ", Availability: " << (isAvailable(donor.lastDonationDate) ? "Available" : "Not Available") << endl;
        }
    }

    void deleteDonor() {
        int id;
        cout << "Enter Donor ID to delete: ";
        cin >> id;

        auto it = find_if(donors.begin(), donors.end(), [id](const Donor& donor) {
            return donor.id == id;
        });

        if (it != donors.end()) {
            donors.erase(it); // Remove the donor from the vector
            saveToFile();     // Save the updated list to the file
            cout << "Donor with ID " << id << " has been deleted successfully.\n";
        } else {
            cout << "Donor with ID " << id << " not found.\n";
        }
    }

    void searchByIDorBloodGroup() {
        int choice;
        cout << "\nSearch by:\n1. ID\n2. Blood Group\nEnter choice: ";
        cin >> choice;
        cin.ignore();
        if (choice == 1) {
            int id;
            cout << "Enter Donor ID: ";
            cin >> id;
            cin.ignore();
            bool found = false;
            for (const auto& donor : donors) {
                if (donor.id == id) {
                    cout << "\nDonor Found:\n";
                    cout << "ID: " << donor.id << ", Name: " << donor.name << ", Blood Group: " << donor.bloodGroup
                         << ", Contact: " << donor.contact << ", Age: " << donor.age
                         << ", Last Donation Date: " << donor.lastDonationDate
                         << ", Availability: " << (isAvailable(donor.lastDonationDate) ? "Available" : "Not Available") << endl;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "No donor found with ID " << id << ".\n";
        } else if (choice == 2) {
            string bloodGroup;
            cout << "Enter Blood Group: ";
            getline(cin, bloodGroup);
            bool found = false;
            for (const auto& donor : donors) {
                if (donor.bloodGroup == bloodGroup) {
                    if (!found) cout << "\nMatching Donors:\n";
                    cout << "ID: " << donor.id << ", Name: " << donor.name
                         << ", Contact: " << donor.contact << ", Age: " << donor.age
                         << ", Last Donation Date: " << donor.lastDonationDate
                         << ", Availability: " << (isAvailable(donor.lastDonationDate) ? "Available" : "Not Available") << endl;
                    found = true;
                }
            }
            if (!found) cout << "No donors found with Blood Group " << bloodGroup << ".\n";
        } else {
            cout << "Invalid choice.\n";
        }
    }

    void recordDonation() {
        int id;
        string date;
        cout << "Enter Donor ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter donation date (YYYY-MM-DD): ";
        getline(cin, date);
        bool found = false;
        for (auto& donor : donors) {
            if (donor.id == id) {
                donor.lastDonationDate = date;
                saveToFile();
                cout << "Donation recorded successfully.\n";
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Donor ID not found.\n";
        }
    }

    void editDonor() {
        int id;
        cout << "Enter Donor ID to edit: ";
        cin >> id;
        cin.ignore();
        auto it = find_if(donors.begin(), donors.end(), [id](const Donor& donor) {
            return donor.id == id;
        });
        if (it != donors.end()) {
            cout << "Editing Donor (leave blank to keep current value):\n";
            cout << "Current Name: " << it->name << "\nNew Name: ";
            string input;
            getline(cin, input);
            if (!input.empty()) it->name = input;

            cout << "Current Blood Group: " << it->bloodGroup << "\nNew Blood Group: ";
            getline(cin, input);
            if (!input.empty()) it->bloodGroup = input;

            cout << "Current Contact: " << it->contact << "\nNew Contact: ";
            getline(cin, input);
            if (!input.empty()) it->contact = input;

            cout << "Current Age: " << it->age << "\nNew Age: ";
            getline(cin, input);
            if (!input.empty()) it->age = stoi(input);

            cout << "Current Last Donation Date: " << it->lastDonationDate << "\nNew Last Donation Date (YYYY-MM-DD): ";
            getline(cin, input);
            if (!input.empty()) it->lastDonationDate = input;

            saveToFile();
            cout << "Donor updated successfully.\n";
        } else {
            cout << "Donor with ID " << id << " not found.\n";
        }
    }
};

int main() {
    BloodBank bb;
    int choice;
    do {
        cout << "\n===== Blood Bank Management System =====\n";
        cout << "1. Add Donor\n";
        cout << "2. Display All Donors\n";
        cout << "3. Search Donor by ID or Blood Group\n";
        cout << "4. Record Donation\n";
        cout << "5. Delete Donor\n";
        cout << "6. Edit Donor\n"; // Added option
        cout << "7. Exit\n";       // Updated exit option
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
            case 1: bb.addDonor(); break;
            case 2: bb.displayAllDonors(); break;
            case 3: bb.searchByIDorBloodGroup(); break;
            case 4: bb.recordDonation(); break;
            case 5: bb.deleteDonor(); break;
            case 6: bb.editDonor(); break; // Call editDonor
            case 7: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 7);
    return 0;
}
