
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// ================= PASSENGER CLASS =================

class passenger
{
protected:
    string name;
    int age;
    float distance;
    float basefare;

public:

    passenger()
    {
        name = "";
        age = 0;
        distance = 0;
        basefare = 0;
    }

    passenger(string n, int a, float d)
    {
        name = n;
        age = a;
        distance = d;
        basefare = 2 * distance;
    }

    virtual float fare()
    {
        return basefare;
    }

    virtual void displaydetails()
    {
        cout << "\nPassenger Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Distance: " << distance << " km" << endl;
        cout << "Base Fare: Rs. " << basefare << endl;
        cout << "Final Fare: Rs. " << fare() << endl;
    }

    float getBaseFare()
    {
        return basefare;
    }

    virtual ~passenger() {}
};


// ================= STUDENT CLASS =================

class student : public passenger
{
    string studentId;

public:

    student(string n, int a, float d, string sI)
        : passenger(n, a, d)
    {
        studentId = sI;
    }

    float fare() override
    {
        return basefare - (basefare * 25.0 / 100);
    }

    void displaydetails() override
    {
        cout << "\n========== STUDENT TICKET ==========" << endl;
        passenger::displaydetails();
        cout << "Student ID: " << studentId << endl;
        cout << "Concession: 25%" << endl;
    }
};


// ================= SENIOR CITIZEN CLASS =================

class seniorCitizen : public passenger
{
protected:
    bool found;

public:

    seniorCitizen(string n, int a, float d)
        : passenger(n, a, d)
    {
        found = (age >= 60);
    }

    float fare() override
    {
        if (found)
            return basefare - (basefare * 30.0 / 100);

        return basefare;
    }

    void displaydetails() override
    {
        cout << "\n========== SENIOR CITIZEN TICKET ==========" << endl;
        passenger::displaydetails();

        if (found)
            cout << "Concession: 30%" << endl;
        else
            cout << "Not eligible for concession" << endl;
    }
};


// ================= DIVYANG CLASS =================

class divyang : public passenger
{
    string disabilitytype;

public:

    divyang(string n, int a, float d, string dI)
        : passenger(n, a, d)
    {
        disabilitytype = dI;
    }

    float fare() override
    {
        return basefare - (basefare * 40.0 / 100);
    }

    void displaydetails() override
    {
        cout << "\n========== DIVYANG TICKET ==========" << endl;
        passenger::displaydetails();
        cout << "Disability Type: " << disabilitytype << endl;
        cout << "Concession: 40%" << endl;
    }
};


// ================= PREMIUM SENIOR CLASS =================

class premiumSenior : public seniorCitizen
{
    string membershipId;

public:

    premiumSenior(string n, int a, float d, string mI)
        : seniorCitizen(n, a, d)
    {
        membershipId = mI;
    }

    float fare() override
    {
        if (age >= 60)
            return basefare - (basefare * 40.0 / 100);

        return basefare;
    }

    void displaydetails() override
    {
        cout << "\n========== PREMIUM SENIOR TICKET ==========" << endl;
        passenger::displaydetails();
        cout << "Membership ID: " << membershipId << endl;
        cout << "Concession: " << (age >= 60 ? "40%" : "Not eligible") << endl;
    }
};


// ================= BUS CLASS =================

class bus
{
    int busNumber;
    string routeName;

    int totalPassengers;
    float totalRevenue;
    float totalConcession;

    vector<passenger*> passengers;

public:

    bus(int b, string r)
    {
        busNumber = b;
        routeName = r;
        totalPassengers = 0;
        totalRevenue = 0;
        totalConcession = 0;
    }

    void addPassenger()
    {
        string name;
        int age, choice;
        float distance;

        cout << "\nEnter Passenger Name: ";
        getline(cin >> ws, name);

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter Travel Distance (KM): ";
        cin >> distance;

        if (age < 0 || distance <= 0)
        {
            cout << "Invalid age or distance!" << endl;
            return;
        }

        cout << "\nSelect Passenger Category" << endl;
        cout << "1. Student" << endl;
        cout << "2. Senior Citizen" << endl;
        cout << "3. Divyang" << endl;
        cout << "4. Premium Senior" << endl;

        cout << "Enter Choice: ";
        cin >> choice;

        passenger* p = nullptr;

        string id;

        switch (choice)
        {
            case 1:
                cout << "Enter Student ID: ";
                cin >> id;

                p = new student(name, age, distance, id);
                break;

            case 2:
                p = new seniorCitizen(name, age, distance);
                break;

            case 3:
                cout << "Enter Disability Type: ";
                getline(cin >> ws, id);

                p = new divyang(name, age, distance, id);
                break;

            case 4:
                cout << "Enter Membership ID: ";
                cin >> id;

                p = new premiumSenior(name, age, distance, id);
                break;

            default:
                cout << "Invalid Category!" << endl;
                return;
        }

        passengers.push_back(p);
        totalPassengers++;

        cout << "\nPassenger Added Successfully!" << endl;
    }

    void displayAllTickets()
    {
        if (passengers.empty())
        {
            cout << "\nNo Passengers Available!" << endl;
            return;
        }

        for (passenger* p : passengers)
        {
            p->displaydetails();
            cout << "---------------------------------" << endl;
        }
    }

    void calculateRevenue()
    {
        totalRevenue = 0;
        totalConcession = 0;

        for (passenger* p : passengers)
        {
            totalRevenue += p->fare();

            totalConcession +=
                p->getBaseFare() - p->fare();
        }
    }

    float getRevenue()
{
    return totalRevenue;
}

    void displaySummary()
    {
        calculateRevenue();

        cout << "\n========== BUS SUMMARY ==========" << endl;

        cout << "Bus Number: " << busNumber << endl;
        cout << "Route: " << routeName << endl;
        cout << "Total Passengers: " << totalPassengers << endl;

        cout << fixed << setprecision(2);

        cout << "Total Revenue: Rs. " << totalRevenue << endl;
        cout << "Total Concession: Rs. " << totalConcession << endl;

        cout << "=================================" << endl;
    }

    ~bus()
    {
        for (passenger* p : passengers)
        {
            delete p;
        }
    }
};


// ================= MAIN FUNCTION =================

int main()
{
    int busNumber;
    string routeName;
    int choice;

    cout << "===================================" << endl;
    cout << "   INTERCITY BUS FARE SYSTEM" << endl;
    cout << "===================================" << endl;

    cout << "Enter Bus Number: ";
    cin >> busNumber;

    cout << "Enter Bus Route: ";
    getline(cin >> ws, routeName);

    bus b1(busNumber, routeName);

    do
    {
        cout << "\n========== MAIN MENU ==========" << endl;
        cout << "1. Add Passenger" << endl;
        cout << "2. Display All Tickets" << endl;
        cout << "3. Calculate Revenue" << endl;
        cout << "4. Display Bus Summary" << endl;
        cout << "5. Exit" << endl;

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                b1.addPassenger();
                break;

            case 2:
                b1.displayAllTickets();
                break;

            case 3:
                b1.calculateRevenue();
                cout << "Total Revenue: Rs. "
                     << fixed << setprecision(2)
                     << b1.getRevenue() << endl;
                break;

            case 4:
                b1.displaySummary();
                break;

            case 5:
                cout << "Thank You for Using Bus Fare System!" << endl;
                break;

            default:
                cout << "Invalid Choice! Try Again." << endl;
        }

    } while (choice != 5);

    return 0;
}
