
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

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
        cout << "Passenger Information" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Distance: " << distance << endl;
        cout << "Final Fare: " << fare() << endl;
    }

    float getBaseFare()
    {
        return basefare;
    }

    virtual ~passenger() {}
};

class student : public passenger
{
    string studentId;
    float finalfare;

public:

    student() : passenger()
    {
        studentId = "";
        finalfare = 0;
    }

    student(string n, int a, float d, string sI)
        : passenger(n, a, d)
    {
        studentId = sI;
        finalfare = 0;
    }

    float fare() override
    {
        finalfare = basefare - (basefare * 25 / 100);
        return finalfare;
    }

    void displaydetails() override
    {
        cout << "\nStudent Details" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Distance: " << distance << endl;
        cout << "Student ID: " << studentId << endl;
        cout << "Base Fare: " << basefare << endl;
        cout << "Final Fare: " << fare() << endl;
    }
};


class seniorCitizen : public passenger
{
protected:
    bool found;
    float finalfare;

public:

    seniorCitizen() : passenger()
    {
        found = false;
        finalfare = 0;
    }

    seniorCitizen(string n, int a, float d)
        : passenger(n, a, d)
    {
        found = (age >= 60);
        finalfare = 0;
    }

    float fare() override
    {
        if (found)
        {
            finalfare = basefare - (basefare * 30 / 100);
        }
        else
        {
            finalfare = basefare;
        }

        return finalfare;
    }

    void displaydetails() override
    {
        cout << "\nSenior Citizen Details" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Distance: " << distance << endl;
        cout << "Base Fare: " << basefare << endl;

        if (found)
            cout << "Concession: 30%" << endl;
        else
            cout << "Not Eligible for Concession" << endl;

        cout << "Final Fare: " << fare() << endl;
    }
};

class divyang : public passenger
{
    string disabilitytype;
    float finalfare;

public:

    divyang() : passenger()
    {
        disabilitytype = "";
        finalfare = 0;
    }

    divyang(string n, int a, float d, string dI)
        : passenger(n, a, d)
    {
        disabilitytype = dI;
        finalfare = 0;
    }

    float fare() override
    {
        finalfare = basefare - (basefare * 40 / 100);
        return finalfare;
    }

    void displaydetails() override
    {
        cout << "\nDivyang Details" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Distance: " << distance << endl;
        cout << "Disability Type: " << disabilitytype << endl;
        cout << "Base Fare: " << basefare << endl;
        cout << "Final Fare: " << fare() << endl;
    }
};

class premiumSenior : public seniorCitizen
{
    string membershipId;
    float finalfare;

public:

    premiumSenior() : seniorCitizen()
    {
        membershipId = "";
        finalfare = 0;
    }

    premiumSenior(string n, int a, float d, string mI)
        : seniorCitizen(n, a, d)
    {
        membershipId = mI;
        finalfare = 0;
    }

    float fare() override
    {
        if (age >= 60)
        {
            finalfare = basefare - (basefare * 40 / 100);
        }
        else
        {
            finalfare = basefare;
        }

        return finalfare;
    }

    void displaydetails() override
    {
        cout << "\nPremium Senior Details" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Distance: " << distance << endl;
        cout << "Membership ID: " << membershipId << endl;
        cout << "Base Fare: " << basefare << endl;
        cout << "Final Fare: " << fare() << endl;
    }
};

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

    void addPassenger(passenger* p)
    {
        passengers.push_back(p);
        totalPassengers++;

        cout << "Passenger added successfully!" << endl;
    }

    void displayAllTickets()
    {
        cout << "\n==================================" << endl;
        cout << "       BUS TICKET DETAILS" << endl;
        cout << "==================================" << endl;

        for (passenger* p : passengers)
        {
            p->displaydetails();

            cout << "----------------------------------" << endl;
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

    void displaySummary()
    {
        calculateRevenue();

        cout << "\n==================================" << endl;
        cout << "         BUS SUMMARY" << endl;
        cout << "==================================" << endl;

        cout << "Bus Number: " << busNumber << endl;
        cout << "Route: " << routeName << endl;
        cout << "Total Passengers: " << totalPassengers << endl;

        cout << fixed << setprecision(2);

        cout << "Total Revenue: Rs. "
             << totalRevenue << endl;

        cout << "Total Concession: Rs. "
             << totalConcession << endl;

        cout << "==================================" << endl;
    }

};

int main()
{
    student s1("Rahul", 20, 100, "ST101");

    seniorCitizen s2("Amit", 65, 100);

    divyang d1("Rohit", 30, 100, "Physical");

    premiumSenior p1("Ramesh", 70, 100, "PR101");

    bus b1(101, "Jaipur to Delhi");

    cout << "\nAdding Passengers..." << endl;

    b1.addPassenger(&s1);
    b1.addPassenger(&s2);
    b1.addPassenger(&d1);
    b1.addPassenger(&p1);

    b1.displayAllTickets();

    b1.displaySummary();

    return 0;
}
