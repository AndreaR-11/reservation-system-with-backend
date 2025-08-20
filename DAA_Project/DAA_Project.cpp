#include "stdafx.h"
#include <direct.h>
#include <iostream>
#include <string>
#include <sqlite3.h>
#include <ctime>
#include <sstream> // Include this for stringstream

using namespace std;

// Helper functions to replace std::to_string
template <typename T>
string to_string_custom(T value) 
{
    ostringstream oss;
    oss << value;
    return oss.str();
}

 
// Define the railway management system class
class RailwayTicketSystem 
{
private:
    sqlite3* db;
    int totalTimeComplexity;

public:
    RailwayTicketSystem(const char* dbFileName);
    ~RailwayTicketSystem();

    void addTrain(int number, const string& name, const string& from,
                  const string& to, int seatsEconomy, int seatsBusiness, double fareEconomy, double fareBusiness);

	void updateTrain(int number, const string& name, const string& from,
                 const string& to, int seatsEconomy, int seatsBusiness, double fareEconomy, double fareBusiness);

	void deleteTrain(int trainNumber);
    void registerUser(const string& destination, const string& name, const string& cnic, int age);

    void bookTicket(const string& destination, int seats, const string& cnic, int trainNumber, const string& ticketClass);
	
	void updateBooking(int bookingID, int newSeats);
    void displayAllBookings();

    void viewBookedTrainsForUser(const string& destination);

    void searchUserByCNIC(const string& cnic);

    void executeSQL(const string& sql);
	void executeSQL(const char* sql);

    int getTimeComplexity() const;

    void incrementTimeComplexity(int complexity);
	  sqlite3* getDatabase() const;
	void createTables();
};
sqlite3* RailwayTicketSystem::getDatabase() const 
{
    return db;
}

void RailwayTicketSystem::executeSQL(const char* sql) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << errMsg << endl;
        sqlite3_free(errMsg);

    } 
	
     
}

void RailwayTicketSystem::createTables() {


	
//    // SQL statements to create the necessary tables
    const char* trainTable = "CREATE TABLE IF NOT EXISTS Train ("
                             "trainNumber INTEGER PRIMARY KEY, "
                             "trainName TEXT, "
                             "fromStation TEXT, "
                             "toStation TEXT, "
                             "seatsAvailableEconomy INTEGER, "
                             "seatsAvailableBusiness INTEGER, "
                             "fareEconomy REAL, "
                             "fareBusiness REAL);";

    const char* userTable = "CREATE TABLE IF NOT EXISTS User ("
                            "destination TEXT, "
                            "name TEXT, "
                            "cnic TEXT PRIMARY KEY, "
                            "age INTEGER);";

    const char* bookingTable = "CREATE TABLE IF NOT EXISTS Booking ("
                               "bookingID INTEGER PRIMARY KEY AUTOINCREMENT, "
                               "cnic TEXT, "
                               "trainNumber INTEGER, "
                               "ticketClass TEXT, "
                               "seats INTEGER, "
                               "fare REAL, "
                               "FOREIGN KEY (cnic) REFERENCES User(cnic), "
                               "FOREIGN KEY (trainNumber) REFERENCES Train(trainNumber));";

    executeSQL(trainTable);
	
    executeSQL(userTable);
	
    executeSQL(bookingTable);
	
	
}

RailwayTicketSystem::RailwayTicketSystem(const char* dbFileName) : totalTimeComplexity(0) {
    int rc = sqlite3_open("railway_system.db", &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        exit(1);
    } else {
        cout << "Opened database successfully\n";
        char buffer[FILENAME_MAX];
        _getcwd(buffer, FILENAME_MAX);
        cout << "Current working directory: " << buffer << endl;
        cout << "Database path: " << buffer << "\\railway_system.db" << endl;
    }

    createTables();
	

	
}

RailwayTicketSystem::~RailwayTicketSystem() {
    sqlite3_close(db);
}


void RailwayTicketSystem::executeSQL(const string& sql)
{
    char* errorMessage = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, 0, &errorMessage);

    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << errorMessage << endl;
        sqlite3_free(errorMessage);
    }
}

void RailwayTicketSystem::addTrain(int number, const string& name, const string& from,
                                   const string& to, int seatsEconomy, int seatsBusiness, double fareEconomy, double fareBusiness) {
    clock_t startTime = clock();

    string sql = "INSERT INTO Train (trainNumber, trainName, fromStation, toStation, seatsAvailableEconomy, seatsAvailableBusiness, fareEconomy, fareBusiness) VALUES (" +
                 to_string_custom(number) + ", '" + name + "', '" + from + "', '" + to + "', " +
                 to_string_custom(seatsEconomy) + ", " + to_string_custom(seatsBusiness) + ", " + to_string_custom(fareEconomy) + ", " + to_string_custom(fareBusiness) + ");";

    executeSQL(sql);

    clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));
}

void RailwayTicketSystem::updateTrain(int number, const string& name, const string& from,
                 const string& to, int seatsEconomy, int seatsBusiness, double fareEconomy, double fareBusiness) {
    clock_t startTime = clock();

    string sql = "UPDATE Train SET trainName = '" + name + "', fromStation = '" + from + "', toStation = '" + to + "', "
                 "seatsAvailableEconomy = " + to_string_custom(seatsEconomy) + ", seatsAvailableBusiness = " + to_string_custom(seatsBusiness) + ", "
                 "fareEconomy = " + to_string_custom(fareEconomy) + ", fareBusiness = " + to_string_custom(fareBusiness) + " "
                 "WHERE trainNumber = " + to_string_custom(number) + ";";
			cout<<"Train Updated Successfully! ";

    executeSQL(sql);

    clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));
}
void RailwayTicketSystem::deleteTrain(int trainNumber) {
    clock_t startTime = clock();

    string sql = "DELETE FROM Train WHERE trainNumber = " + to_string_custom(trainNumber) + ";";
	cout<<"Train Deleted Successfully!";
    executeSQL(sql);

    clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));
}

void RailwayTicketSystem::registerUser(const string& destination, const string& name, const string& cnic, int age) {
    clock_t startTime = clock();

    string sql = "INSERT INTO User (destination, name, cnic, age) VALUES ('" +
                 destination + "', '" + name + "', '" + cnic + "', " + to_string_custom(age) + ");";

    executeSQL(sql);

    clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));

    if (age >= 60) {
        cout << "Congratulations! You are eligible for a 50% discount.\n";
    }
}

void RailwayTicketSystem::updateBooking(int bookingID, int newSeats) {
    clock_t startTime = clock();

    // Retrieve current booking details
    string sqlSelect = "SELECT trainNumber, ticketClass, seats FROM Booking WHERE bookingID = " +to_string_custom(bookingID) + ";";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sqlSelect.c_str(), -1, &stmt, nullptr);

    if (rc != SQLITE_OK) {
        cerr << "Failed to retrieve booking details." << endl;
        sqlite3_finalize(stmt);
        return;
    }

    int trainNumber = 0;
    string ticketClass;
    int currentSeats = 0;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        trainNumber = sqlite3_column_int(stmt, 0);
        ticketClass = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        currentSeats = sqlite3_column_int(stmt, 2);
    } else {
        cerr << "Booking ID not found." << endl;
        sqlite3_finalize(stmt);
        return;
    }

    sqlite3_finalize(stmt);

    // Calculate new fare and update booking
    double fare = 0;
    string fareColumn = (ticketClass == "Economy") ? "fareEconomy" : "fareBusiness";
    string sqlFare = "SELECT " + fareColumn + " FROM Train WHERE trainNumber = " + to_string_custom(trainNumber) + ";";

    rc = sqlite3_prepare_v2(db, sqlFare.c_str(), -1, &stmt, nullptr);

    if (rc == SQLITE_OK && sqlite3_step(stmt) == SQLITE_ROW) {
        fare = sqlite3_column_double(stmt, 0);
    } else {
        cerr << "Failed to retrieve fare for train " << trainNumber << endl;
        sqlite3_finalize(stmt);
        return;
    }
    sqlite3_finalize(stmt);

    double newTotalFare = newSeats * fare; // Calculate new total fare

    // Update booking with new seat count and fare
    const char* sqlUpdate = "UPDATE Booking SET seats = ?, fare = ? WHERE bookingID = ?;";
    rc = sqlite3_prepare_v2(db, sqlUpdate, -1, &stmt, nullptr);

    if (rc != SQLITE_OK) {
        cerr << "Failed to prepare SQL statement for update." << endl;
        sqlite3_finalize(stmt);
        return;
    }

    sqlite3_bind_int(stmt, 1, newSeats);
    sqlite3_bind_double(stmt, 2, newTotalFare);
    sqlite3_bind_int(stmt, 3, bookingID);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Error updating booking: " << sqlite3_errmsg(db) << endl;
    } else {
        cout << "Booking updated successfully. New seat count: " << newSeats << ", New fare: " << newTotalFare << endl;
    }

    sqlite3_finalize(stmt);

    clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));
}


void RailwayTicketSystem::bookTicket(const string& destination, int seats, const string& cnic, int trainNumber, const string& ticketClass) {
    clock_t startTime = clock();

    double fare = 0;
    string fareColumn = (ticketClass == "Economy") ? "fareEconomy" : "fareBusiness";
    string sqlFare = "SELECT " + fareColumn + " FROM Train WHERE trainNumber = " + to_string(static_cast<long long>(trainNumber)) + ";";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(getDatabase(), sqlFare.c_str(), -1, &stmt, nullptr);

    if (rc == SQLITE_OK && sqlite3_step(stmt) == SQLITE_ROW) {
        fare = sqlite3_column_double(stmt, 0);
    } else {
        cerr << "Failed to retrieve fare for train " << trainNumber << endl;
        sqlite3_finalize(stmt);
        return;
    }
    sqlite3_finalize(stmt);

    double totalFare = seats * fare; // Calculate total fare
    cout << "Your total fare is: " << totalFare << endl; // Display total fare

    const char* sql = "INSERT INTO Booking (cnic, trainNumber, ticketClass, seats, fare) VALUES (?, ?, ?, ?, ?);";
    rc = sqlite3_prepare_v2(getDatabase(), sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        cerr << "Failed to prepare SQL statement: " << sqlite3_errmsg(getDatabase()) << endl;
        return;
    }

    sqlite3_bind_text(stmt, 1, cnic.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, trainNumber);
    sqlite3_bind_text(stmt, 3, ticketClass.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 4, seats);
    sqlite3_bind_double(stmt, 5, totalFare);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Error inserting data: " << sqlite3_errmsg(getDatabase()) << endl;
    } else {
        cout << "Ticket booked successfully for destination: " << destination << ", seats: " << seats << endl;
    }

    sqlite3_finalize(stmt);

    clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));
}




void RailwayTicketSystem::viewBookedTrainsForUser(const string& cnic) 
{
	clock_t startTime = clock();

    string sql = "SELECT Booking.bookingID, Train.trainNumber, Train.trainName, Booking.cnic, Booking.ticketClass, Booking.seats, Booking.fare "
                      "FROM Booking "
                      "INNER JOIN Train ON Booking.trainNumber = Train.trainNumber "
                      "WHERE Booking.cnic = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

    if (rc == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, cnic.c_str(), -1, SQLITE_STATIC);

        int count = 0;
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            count++;
            int bookingID = sqlite3_column_int(stmt, 0);
            int trainNumber = sqlite3_column_int(stmt, 1);
            const char* trainName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            const char* bookingCnic = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            const char* ticketClass = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            int seats = sqlite3_column_int(stmt, 5);
            double fare = sqlite3_column_double(stmt, 6);

            cout << "Booking ID: " << bookingID << ", Train Number: " << trainNumber
                      << ", Train Name: " << trainName << ", CNIC: " << bookingCnic
                      << ", Ticket Class: " << ticketClass << ", Seats: " << seats
                      << ", Fare: " << fare << std::endl;
        }
        if (count == 0) {
            cout << "No bookings found for CNIC: " << cnic << endl;
        }
    } else {
        cerr << "SQL error: " << sqlite3_errmsg(db) << endl;
    }

    sqlite3_finalize(stmt);

	clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));

}


void RailwayTicketSystem::searchUserByCNIC(const string& cnic) {
    clock_t startTime = clock();

    string sql = "SELECT destination, name, cnic, age FROM User WHERE cnic = '" + cnic + "';";
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

	bool userFound = false;

    if (rc == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			userFound=true;
            // Fetch data from the current row
            const char* destination = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            const char* userCnic = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            int age = sqlite3_column_int(stmt, 3);

            // Display fetched data
            cout << "Destination: " << destination << ", Name: " << name
                 << ", CNIC: " << userCnic << ", Age: " << age << endl;
        }
    }
	if (!userFound)
	{
            cout << "CNIC not found!" << endl;
	}
	else 
	{
        cerr << "SQL error: " << sqlite3_errmsg(db) << endl;
    }

    sqlite3_finalize(stmt);

    clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));
}


void RailwayTicketSystem::displayAllBookings() {
	clock_t startTime = clock();

    string sql = "SELECT Booking.bookingID, Train.trainNumber, Train.trainName, Booking.cnic, Booking.ticketClass, Booking.seats, Booking.fare "
                 "FROM Booking "
                 "INNER JOIN Train ON Booking.trainNumber = Train.trainNumber;";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

    if (rc == SQLITE_OK) {
        int count = 0;
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            count++;
            int bookingID = sqlite3_column_int(stmt, 0);
            int trainNumber = sqlite3_column_int(stmt, 1);
            const char* trainName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            const char* cnic = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            const char* ticketClass = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            int seats = sqlite3_column_int(stmt, 5);
            double fare = sqlite3_column_double(stmt, 6);

            cout << "Booking ID: " << bookingID << ", Train Number: " << trainNumber
                 << ", Train Name: " << trainName << ", CNIC: " << cnic
                 << ", Ticket Class: " << ticketClass << ", Seats: " << seats
                 << ", Fare: " << fare << endl;
        }
        if (count == 0) {
            cout << "No bookings found." << endl;
        }
    } else {
        cerr << "SQL error: " << sqlite3_errmsg(db) << endl;
    }

    sqlite3_finalize(stmt);

	clock_t endTime = clock();
    incrementTimeComplexity(static_cast<int>(endTime - startTime));
}

int RailwayTicketSystem::getTimeComplexity() const 
{
    return totalTimeComplexity;
}

void RailwayTicketSystem::incrementTimeComplexity(int complexity) {
    totalTimeComplexity += complexity;
}

void adminInterface(RailwayTicketSystem& ticketSystem) {
    int adminOption;

	string cnic;
    do {
        cout << "\n===== Admin Interface =====\n";
        cout << "1. Add Train\n";
        cout << "2. Update Train\n";
		cout << "3. Delete Train\n";
		cout << "4. View All Bookings\n";
        cout << "5. Search Persons Aged 60 or Above\n";
        cout << "6. Search User by CNIC\n";
        cout << "7. Return to Main Menu\n";
        cout << "Enter option: ";
        cin >> adminOption;

        switch (adminOption) {
        case 1: {
            int number, seatsEconomy, seatsBusiness;
            string name, from, to;
            double fareEconomy, fareBusiness;

            cout << "Enter train number: ";
            cin >> number;
            cout << "Enter train name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter from station: ";
            getline(cin, from);
            cout << "Enter to station: ";
            getline(cin, to);
            cout << "Enter available seats in economy class: ";
            cin >> seatsEconomy;
            cout << "Enter available seats in business class: ";
            cin >> seatsBusiness;
            cout << "Enter fare for economy class: ";
            cin >> fareEconomy;
            cout << "Enter fare for business class: ";
            cin >> fareBusiness;

            ticketSystem.addTrain(number, name, from, to, seatsEconomy, seatsBusiness, fareEconomy, fareBusiness);
            break;
        }
	case 2: {
            // Update Train
            int number, seatsEconomy, seatsBusiness;
            string name, from, to;
            double fareEconomy, fareBusiness;

            cout << "Enter train number to update: ";
            cin >> number;
            cout << "Enter updated train name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter updated from station: ";
            getline(cin, from);
            cout << "Enter updated to station: ";
            getline(cin, to);
            cout << "Enter updated available seats in economy class: ";
            cin >> seatsEconomy;
            cout << "Enter updated available seats in business class: ";
            cin >> seatsBusiness;
            cout << "Enter updated fare for economy class: ";
            cin >> fareEconomy;
            cout << "Enter updated fare for business class: ";
            cin >> fareBusiness;

            ticketSystem.updateTrain(number, name, from, to, seatsEconomy, seatsBusiness, fareEconomy, fareBusiness);
            break;
        }
        case 3: {
            // Delete Train
            int number;
            cout << "Enter train number to delete: ";
            cin >> number;

            ticketSystem.deleteTrain(number);
            break;
				}
        case 4:

            ticketSystem.displayAllBookings();
            break;
        case 5:

			{
				string sql = "SELECT destination, name, cnic, age FROM User WHERE age >= 60;";
				sqlite3_stmt* stmt;
				int rc = sqlite3_prepare_v2(ticketSystem.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

				if (rc == SQLITE_OK) {
					int count = 0;
					while (sqlite3_step(stmt) == SQLITE_ROW) {
						count++;
						const char* destination = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
						const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
						const char* userCnic = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
						int age = sqlite3_column_int(stmt, 3);

						cout << "Destination: " << destination << ", Name: " << name
							  << ", CNIC: " << userCnic << ", Age: " << age << endl;
					}
					if (count == 0) {
						cout << "No persons aged 60 or above found.\n";
					}
				} else {
					cerr << "SQL error: " << sqlite3_errmsg(ticketSystem.getDatabase()) << endl;
				}

				sqlite3_finalize(stmt);
				break;
			}

        case 6:
            
				cout << "Enter CNIC to search: ";
				cin >> cnic;

				// Call the RailwayTicketSystem function to search by CNIC
				ticketSystem.searchUserByCNIC(cnic);
				
            break;
        case 7:
            cout << "Returning to Main Menu...\n";
            break;
        default:
            cout << "Invalid option. Try again.\n";
        }
    } while (adminOption != 7);
}

void userInterface(RailwayTicketSystem& ticketSystem) 
{
    int userOption;
   string destination, userName, userCNIC;

	 do {
        cout << "\n===== User Interface =====\n";
        cout << "1. Register User\n";
        cout << "2. Book Ticket\n";
		cout << "3. Update Bookings\n";
        cout << "4. View Bookings\n";
        cout << "5. Exit\n";
        cout << "Enter option: ";
        cin >> userOption;

        switch (userOption) {
        case 1: {
            cout << "Enter destination: ";
            cin.ignore();
            getline(cin, destination);
            cout << "Enter your name: ";
            getline(cin, userName);
            cout << "Enter your CNIC: ";
            cin >> userCNIC;

            int age;
            cout << "Enter your age: ";
            cin >> age;

            ticketSystem.registerUser(destination, userName, userCNIC, age);
            break;
        }
        case 2: {
           cout << "Enter destination: ";
           cin.ignore();
            getline(std::cin, destination);

            int seats;
            cout << "Enter the number of seats: ";
            cin >> seats;

            string cnic;
            int trainNumber;
            string ticketClass;
			
			cout << "Enter your CNIC: ";
            cin >> cnic;
            cout << "Enter train number: ";
            cin >> trainNumber;
            cout << "Enter ticket class (Economy/Business): ";
            cin.ignore();
            getline(std::cin, ticketClass);

            ticketSystem.bookTicket(destination, seats, cnic, trainNumber, ticketClass);
            break;
        }
		case 3: {
           
			int bookingID, newSeats;

            cout << "Enter booking ID to update: ";
            cin >> bookingID;
            cout << "Enter new number of seats: ";
            cin >> newSeats;

            ticketSystem.updateBooking(bookingID, newSeats);
            break;
        
        }
        case 4: {
            cout << "Enter CNIC: ";
            cin.ignore();
            getline(std::cin, userCNIC);

            ticketSystem.viewBookedTrainsForUser(userCNIC);
            break;
        }
        case 5:
            cout << "Exiting User Interface...\n";
            break;
        default:
            cout << "Invalid option. Try again.\n";
        }
    } while (userOption != 5);
}



int _tmain(int argc, _TCHAR* argv[])
{
    RailwayTicketSystem ticketSystem("railway_ticket_system.db");
	ticketSystem.createTables();

    int menuOption;
    do {
        cout << "\n===== Main Menu =====\n";
        cout << "1. Admin Interface\n";
        cout << "2. User Interface\n";
        cout << "3. Exit\n";
        cout << "Enter option: ";
        cin >> menuOption;

        switch (menuOption) {
        case 1:
            adminInterface(ticketSystem);
            break;
        case 2:
            userInterface(ticketSystem);
            break;
        case 3:
            cout << "Exiting the program...\n";
            break;
        default:
            cout << "Invalid option. Try again.\n";
        }
    } while (menuOption != 3);

    cout << "Total time complexity: " << ticketSystem.getTimeComplexity() << " clock ticks\n";
	cout << "Press Enter to exit...";
    cin.ignore();
    cin.get();
    return 0;
}
