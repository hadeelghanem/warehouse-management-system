#pragma once
#include <string>
#include <vector>
#include "Volunteer.h"
#include <fstream>
#include <queue>
#include "Order.h"
#include "Customer.h"
#include "Action.h"

class BaseAction;
class Volunteer;

// Warehouse responsible for Volunteers, Customers Actions, and Orders.

class WareHouse
{

public:
    WareHouse(const string &configFilePath);

    // Rule of 5
    // destructor
    ~WareHouse();
    // copy constructor
    WareHouse(WareHouse &other);
    // move constructor
    WareHouse(WareHouse &&other); // done
    // copy assignment operator
    WareHouse &operator=(const WareHouse &other);
    // move assignment operator
    WareHouse &operator=(WareHouse &&other);
    void cleanWarehouse();
    void deepCopy(const WareHouse& other);

    void start();
    void addOrder(Order *order);
    void addAction(BaseAction *action);
    Customer &getCustomer(int customerId) const;
    Volunteer &getVolunteer(int volunteerId) const;
    Order &getOrder(int orderId) const;
    const vector<BaseAction *> &getActions() const;
    void close();
    void open();
    void setIsopen(bool close);
    vector<Volunteer *>& getVol();         // returns volunteers vector
    vector<Order *>& getPen();             // returns pendingOrders vector
    vector<Order *>& getinProc();          // returns  inProcessOrders vector
    vector<Order *>& getComp();            // return completedOrders vector
    vector<Customer *>& getCus();          // return cusromers vector
    int getcounterID();                   // returns order  counterID
    void addcustomer(Customer *Customer); // add customer to the customers vector
    int getcustomercount();               // returns customerCounter

private:
    bool isOpen;
    vector<BaseAction *> actionsLog;
    vector<Volunteer *> volunteers;
    vector<Order *> pendingOrders;
    vector<Order *> inProcessOrders;
    vector<Order *> completedOrders;
    vector<Customer *> customers;
    int customerCounter=0;  // For assigning unique customer IDs
    int volunteerCounter=0; // For assigning unique volunteer IDs
    int counterID = 0;    // this counter counts the num of orders added to the warehouse so far and gives the order Nan ID
    // accourding to the counter value
};