# 🚌 Intercity Bus Fare & Concession Calculator

## 📌 Project Overview
The **Intercity Bus Fare & Concession Calculator** is a C++ console-based application that calculates bus ticket fares based on passenger categories. It uses Object-Oriented Programming (OOP) concepts such as inheritance, polymorphism, encapsulation, and dynamic memory allocation.

The system collects passenger details from the user, calculates ticket fares, applies eligible concessions, and maintains the total bus revenue.

## 🎯 Features
- Accepts passenger details from the user.
- Supports multiple passenger categories.
- Automatically calculates ticket fares based on travel distance.
- Applies category-based concessions.
- Displays individual passenger ticket details.
- Calculates total revenue and total concessions.
- Provides a menu-driven interface.

## 💰 Fare & Concession Rules

| Passenger Category | Concession |
|---|---:|
| Normal Passenger | 0% |
| Student | 25% |
| Senior Citizen (Age 60+) | 30% |
| Divyang Passenger | 40% |
| Premium Senior Citizen (Age 60+) | 40% |

**Base fare:** ₹2 per kilometre.

*Note: These rates are illustrative project rules, not official government bus fare policies.*

## 🧠 OOP Concepts Used

1. **Inheritance:** Student, Senior Citizen and Divyang classes inherit from the Passenger class. Premium Senior Citizen inherits from Senior Citizen.
2. **Multilevel Inheritance:** Passenger → Senior Citizen → Premium Senior Citizen.
3. **Polymorphism:** Virtual functions and function overriding are used for category-specific fare calculations.
4. **Encapsulation:** Classes organize passenger information and related operations.
5. **Dynamic Memory Allocation:** Passenger objects are created dynamically.
6. **Composition/Association:** The Bus class manages passenger records and revenue.

## 🏗️ Class Structure

```text
                 Passenger
                /    |     \
          Student  SeniorCitizen  Divyang
                       |
                 PremiumSenior

                    Bus
             (Manages Passengers)
```

## 🛠️ Technologies Used
- Programming Language: C++
- Concepts: Object-Oriented Programming
- Compiler: GCC / MinGW
- IDE: VS Code / Code::Blocks

## 📋 Menu Options
The program provides a menu-driven interface with options to:

1. Add Passenger
2. Display All Tickets
3. Calculate Revenue
4. Display Bus Summary
5. Exit

## 📊 Expected Output
The program asks for bus details and passenger information, then displays ticket details with the applicable concession and final fare.

## 🚀 Future Improvements
- Store passenger records in files or a database.
- Add online ticket booking.
- Generate printable tickets.
- Add seat availability management.
- Implement input validation and improved error handling.

## 👨‍💻 Project Information
**Project Name:** Intercity Bus Fare & Concession Calculator  
**Language:** C++  
**Project Type:** OOP Mini Project  
**Domain:** Transportation Management

---

⭐ If you find this project useful, feel free to star the repository!