#include <iostream>
#include <vector>
#include <map>
using namespace std;

// --- Ride Class ---
class Ride {
public:
    int ride_id ;
    int rider_id;   
    int driver_id;  // Driver's user id (-1 if not assigned)
    string pickup_location;
    string drop_location;
    string status;  // requested, accepted, ongoing, completed

    Ride(int r_id, int rider, const string& pickup, const string& drop)
        : ride_id(r_id), rider_id(rider), driver_id(-1),
          pickup_location(pickup), drop_location(drop), status("requested") {}
};

// Global storage of all rides
vector<Ride> allRides;

// --- Base User Class ---
class User {
protected:
    int id;
    string username;
    string password;
    string email;
    long contact;
    bool ifLoggedIn;

public:
    enum role { RIDER, DRIVER } userRole;
    static map<string, string> users; // username -> password

    User(string uname, string pwd, string mail, long cont, role r)
        : username(uname), password(pwd), email(mail), contact(cont), userRole(r), ifLoggedIn(false)
    {
        id = users.size() + 1;
        users[username] = password;
        cout << "Account created for " << username << " with ID " << id << endl;
    }

    bool login(string uname, string pwd)
    {
        auto it = users.find(uname);
        if (it != users.end() && it->second == pwd) {
            ifLoggedIn = true;
            cout << uname << " logged in successfully!" << endl;
            return true;
        }
        cout << "Login failed for: " << uname << endl;
        return false;
    }

    int getId() { return id; }
};

// Definition of static map
map<string, string> User::users;

// --- Customer Class ---
class Customer : public User {
public:
    Customer(string uname, string pwd, string mail, long cont)
        : User(uname, pwd, mail, cont, RIDER) {}

    void requestRide(const string& pickup, const string& drop )
    {
        int newRideId = allRides.size() + 1;
        Ride r(newRideId, id, pickup, drop);
        allRides.push_back(r);
        cout << "Ride requested! Ride ID: " << newRideId << endl;
    }
    
    void cancelRide(int ride_id)
    {
        for (auto& r : allRides) {
            if (r.ride_id == ride_id && r.rider_id == id) {
                if (r.status == "requested") {
                    r.status = "canceled";
                    cout << "Ride " << ride_id << " canceled by customer " << username << endl;
                } else {
                    cout << "Cannot cancel ride " << ride_id << ". Status is: " << r.status << endl;
                }
                return;
            }
        }
        cout << "Ride not found or does not belong to customer " << username << endl;
    }

    void showPreviousRides()
    {
        cout << "Previous rides for customer " << username << ":\n";
        for (auto& r : allRides) {
            if (r.rider_id == id && r.status== "completed") {
                cout << "Ride ID: " << r.ride_id
                     << " | Pickup: " << r.pickup_location
                     << " | Drop: " << r.drop_location
                     << " | Status: " << r.status << endl;
            }
        }
    }
};

// --- Driver Class ---
class Driver : public User {
public:
    Driver(string uname, string pwd, string mail, long cont)
        : User(uname, pwd, mail, cont, DRIVER) {}

    void showRequestedRides()
    {
        cout << "Requested rides available:\n";
        for (auto& r : allRides) {
            if (r.status == "requested") {
                cout << "Ride ID: " << r.ride_id
                     << " | Pickup: " << r.pickup_location
                     << " | Drop: " << r.drop_location
                     << " | Rider ID: " << r.rider_id  
                     << " | Status  : " <<r.status<<endl ;
            }
        }
    }

    void acceptRide(int ride_id)
    {
        for (auto& r : allRides) {
            if (r.ride_id == ride_id && r.status == "requested") {
                r.status = "accepted";
                r.driver_id = id;
                cout << "Ride " << ride_id << " accepted by Driver " << username << endl;
                return;
            }
        }
        cout << "Ride not found or already accepted or may be cancelled.\n";
    }

    void showPreviousRides()
    {
        cout << "Previous rides accepted by driver " << username << ":\n";
        for (auto& r : allRides) {
            if (r.driver_id == id) {
                cout << "Ride ID: " << r.ride_id
                     << " | Pickup: " << r.pickup_location
                     << " | Drop: " << r.drop_location
                     << " | Status: " << r.status << endl;
            }
        }
    }
};


void showAllRides() {
    cout << "\n--- All rides in the system ---\n";
    for (auto& r : allRides) {
        cout << "Ride ID: " << r.ride_id
             << " | Rider ID: " << r.rider_id
             << " | Driver ID: " << (r.driver_id == -1 ? 0 : r.driver_id)
             << " | Pickup: " << r.pickup_location
             << " | Drop: " << r.drop_location
             << " | Status: " << r.status << endl;
    }
}

// --- Demo ---
int main()
{
    // Create users
    Customer c1("Alice", "pass1", "alice@mail.com", 1234567890);
    Customer c2("Bob", "pass2", "bob@mail.com", 9876543210);

    Driver d1("Charlie", "driver1", "charlie@mail.com", 111222333);

    // Customers request rides
    c1.requestRide("Airport", "Mall");
    c2.requestRide("Station", "Park");

    
    
     c2.cancelRide(2) ;
     d1.acceptRide(2);
  
     d1.showRequestedRides();
    // c1.showPreviousRides();
    // d1.showPreviousRides();
    
     showAllRides() ;
    
   
    return 0;
}
