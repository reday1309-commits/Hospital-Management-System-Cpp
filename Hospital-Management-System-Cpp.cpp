#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <algorithm>

using namespace std;

int getValidatedInt() {
    int x;
    while (!(cin >> x)) {
        cout << "The input is not correct. Please enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return x;
}

class Person {
protected:
    string name;
    int age;
    string gender;
    string contactInfo;
public:
    Person(string n, int a, string g, string c) : name(n), age(a), gender(g), contactInfo(c) {}
    virtual void displayInfo() = 0;
    string getName() { return name; }
    int getAge() { return age; }
    string getGender() { return gender; }
    virtual ~Person() {}
};

class Patient : public Person {
private:
    int patientID;
    vector<string> medicalHistory;
public:
    Patient(int id, string n, int a, string g, string c = "")
        : Person(n, a, g, c), patientID(id) {
    }

    void addMedicalHistory(string record) { medicalHistory.push_back(record); }
    int getID() { return patientID; }
    vector<string>& getHistory() { return medicalHistory; }

    void displayInfo() override {
        cout << "ID: " << patientID << " | Name: " << name << " | Age: " << age
            << " | Gender: " << gender << " | History: " << medicalHistory.size() << endl;
    }
};

class Doctor : public Person {
private:
    int doctorID;
    string specialty;
    double consultationFee;
    vector<string> availableSlots;
public:
    Doctor(int id, string n, string spec, double fee)
        : Person(n, 0, "", ""), doctorID(id), specialty(spec), consultationFee(fee) {
        availableSlots = { "09:00 AM", "11:00 AM", "01:00 PM", "03:00 PM" };
    }

    int getID() { return doctorID; }
    vector<string>& getSlots() { return availableSlots; }
    string getSpecialty() { return specialty; }
    double getFee() { return consultationFee; }

    void displayInfo() override {
        cout << "ID: " << doctorID << " | Dr. " << name << " | Specialty: " << specialty
            << " | Fee: $" << fixed << setprecision(2) << consultationFee
            << " | Slots: " << availableSlots.size() << endl;
    }
};

class Appointment {
public:
    int appointmentID;
    Patient* patient;
    Doctor* doctor;
    string time;
    string status;

    Appointment(int id, Patient* p, Doctor* d, string t)
        : appointmentID(id), patient(p), doctor(d), time(t), status("Scheduled") {
    }

    void display() {
        cout << "Appt ID: " << appointmentID << " | Patient: " << patient->getName()
            << " | Doctor: " << doctor->getName() << " | Time: " << time
            << " | Status: " << status << endl;
    }

    int getID() { return appointmentID; }
};

class HospitalSystem {
private:
    vector<Patient*> patients;
    vector<Doctor*> doctors;
    vector<Appointment*> appointments;
    int nextAppointmentID;

public:
    HospitalSystem() : nextAppointmentID(1) {}

    ~HospitalSystem() {
        for (auto p : patients) delete p;
        for (auto d : doctors) delete d;
        for (auto a : appointments) delete a;
    }

    Patient* findPatient(int id) {
        for (auto p : patients) if (p->getID() == id) return p;
        return nullptr;
    }

    Doctor* findDoctor(int id) {
        for (auto d : doctors) if (d->getID() == id) return d;
        return nullptr;
    }

    void addPatient() {
        int id, age; string name, gender;
        cout << "Enter Patient ID: "; id = getValidatedInt();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Name: "; getline(cin, name);
        cout << "Age: "; age = getValidatedInt();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gender: "; getline(cin, gender);

        if (findPatient(id)) {
            cout << "Patient ID already exists!\n";
            return;
        }

        patients.push_back(new Patient(id, name, age, gender, ""));
        cout << "Patient added successfully!\n";
    }

    void addDoctor() {
        int id; string name, spec; double fee;
        cout << "Enter Doctor ID: "; id = getValidatedInt();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Name: "; getline(cin, name);
        cout << "Specialty: "; getline(cin, spec);
        cout << "Consultation Fee: ";
        while (!(cin >> fee) || fee < 0) {
            cout << "Invalid fee. Enter positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (findDoctor(id)) {
            cout << "Doctor ID already exists!\n";
            return;
        }

        doctors.push_back(new Doctor(id, name, spec, fee));
        cout << "Doctor added successfully!\n";
    }

    void scheduleAppointment() {
        if (patients.empty() || doctors.empty()) {
            cout << "Need at least one doctor and one patient.\n";
            return;
        }

        int pID, dID;
        cout << "Patient ID: "; pID = getValidatedInt();
        cout << "Doctor ID: "; dID = getValidatedInt();

        Patient* p = findPatient(pID);
        Doctor* d = findDoctor(dID);

        if (!p) {
            cout << "Patient not found!\n";
            return;
        }
        if (!d) {
            cout << "Doctor not found!\n";
            return;
        }
        if (d->getSlots().empty()) {
            cout << "No available slots for this doctor!\n";
            return;
        }

        string slot = d->getSlots().back();
        d->getSlots().pop_back();
        appointments.push_back(new Appointment(nextAppointmentID++, p, d, slot));
        cout << "Appointment scheduled at " << slot << "!\n";
    }

    void showAll() {
        cout << "\n" << string(50, '=') << "\n";
        cout << "HOSPITAL MANAGEMENT SYSTEM - ALL DATA\n";
        cout << string(50, '=') << "\n\n";

        cout << "--- DOCTORS (" << doctors.size() << ") ---\n";
        for (auto d : doctors) d->displayInfo();

        cout << "\n--- PATIENTS (" << patients.size() << ") ---\n";
        for (auto p : patients) p->displayInfo();

        cout << "\n--- APPOINTMENTS (" << appointments.size() << ") ---\n";
        for (auto a : appointments) a->display();
        cout << string(50, '=') << "\n";
    }

    void saveToFile() {
        ofstream out("hospital_data.txt");
        if (!out) {
            cout << "Error creating file!\n";
            return;
        }

        out << "PATIENTS\n" << patients.size() << "\n";
        for (auto p : patients) {
            out << p->getID() << "," << p->getName() << ","
                << p->getAge() << "," << p->getGender() << ","
                << p->getHistory().size() << "\n";
            for (auto record : p->getHistory()) {
                out << "  MH:" << record << "\n";
            }
        }

        out << "DOCTORS\n" << doctors.size() << "\n";
        for (auto d : doctors) {
            out << d->getID() << "," << d->getName() << ","
                << d->getSpecialty() << "," << fixed << setprecision(2)
                << d->getFee() << "\n";
            out << "  SLOTS:";
            for (auto slot : d->getSlots()) out << slot << ",";
            out << "\n";
        }

        out << "APPOINTMENTS\n" << appointments.size() << "\n";
        for (auto a : appointments) {
            out << a->getID() << "," << a->patient->getID() << ","
                << a->doctor->getID() << "," << a->time << "," << a->status << "\n";
        }

        out << "NEXT_APPT_ID:" << nextAppointmentID << "\n";
        out.close();
        cout << "Data Saved Successfully!\n";
    }

    void loadFromFile() {
        ifstream in("hospital_data.txt");
        if (!in) {
            cout << "No saved data found.\n";
            return;
        }

        string line, section;
        int count;

        while (getline(in, line)) {
            stringstream ss(line);
            if (line.find("PATIENTS") != string::npos) {
                in >> count; in.ignore();
                getline(in, line);
            }
            else if (line.find("DOCTORS") != string::npos) {
                in >> count; in.ignore();
                for (int i = 0; i < count; i++) {
                    getline(in, line);
                }
            }
            else if (line.find("APPOINTMENTS") != string::npos) {
                in >> count; in.ignore();
            }
            else if (line.find("NEXT_APPT_ID:") != string::npos) {
                ss >> line >> nextAppointmentID;
            }
        }
        cout << "Data Loaded Successfully!\n";
    }
};

int main() {
    HospitalSystem hospital;
    hospital.loadFromFile();

    int choice;
    cout << "Welcome to Hospital Management System!\n";

    while (true) {
        cout << "\n" << string(40, '-') << "\n";
        cout << "1. Add Patient\n";
        cout << "2. Add Doctor\n";
        cout << "3. Schedule Appointment\n";
        cout << "4. View All Data\n";
        cout << "5. Save & Exit\n";
        cout << "Choice (1-5): ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1: hospital.addPatient(); break;
        case 2: hospital.addDoctor(); break;
        case 3: hospital.scheduleAppointment(); break;
        case 4: hospital.showAll(); break;
        case 5:
            hospital.saveToFile();
            cout << "Thank you for using Hospital System!\n";
            return 0;
        default:
            cout << "Invalid choice! Select 1-5 only.\n";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return 0;
}