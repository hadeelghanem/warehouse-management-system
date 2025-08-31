#include "../include/WareHouse.h"
#include <iostream>
#include <sstream>
#include <string>


WareHouse::WareHouse(const string &configFilePath) : isOpen(false), actionsLog(), volunteers(), pendingOrders(), inProcessOrders(), completedOrders(), customers(), customerCounter(0),
                                                     volunteerCounter(0), counterID(0)
{
    std::ifstream inFile;
    inFile.open(configFilePath);
    if (!inFile)
    {
        std::cerr << "Unable to open file " << configFilePath << std::endl;
        exit(1);
    }

    std::string line;
    while (getline(inFile, line))
    {
        if (!(line.empty()) && line.at(0) != '#')
        {
            std::istringstream stream(line);
            string data;
            stream >> data;
            if (data == "customer")
            {
                string name, type;
                int distance, orders;
                stream >> name >> type >> distance >> orders;
                if (type == "civilian")
                {
                    customers.push_back(new CivilianCustomer(customerCounter, name, distance, orders));
                }
                else
                {
                    customers.push_back(new SoldierCustomer(customerCounter, name, distance, orders));
                }
                customerCounter++;
            }
            else if (data == "volunteer")
            {
                
                string name, type;
                int distance, stepdistance, orders;
                stream >> name >> type >> distance >> stepdistance >> orders;
                if (type == "collector")
                {
                    volunteers.push_back(new CollectorVolunteer(volunteerCounter, name, distance));
                }
                else if (type == "limited_collector")
                {
                    volunteers.push_back(new LimitedCollectorVolunteer(volunteerCounter, name, distance, stepdistance));
                }
                else if (type == "driver")
                {
                    volunteers.push_back(new DriverVolunteer(volunteerCounter, name, distance, stepdistance));
                }
                else if (type == "limited_driver")
                {
                    volunteers.push_back(new LimitedDriverVolunteer(volunteerCounter, name, distance, stepdistance, orders));
                }
                volunteerCounter++;
            }
        }
    }
}

void WareHouse::start()
{
    open();
    std::cout << "WareHouse is open!" << std::endl;
    while (isOpen)
    {
        string line;
        std::getline(std::cin, line);
        if (!(line.empty()))
        {
            std::istringstream stream(line);
            string data;
            stream >> data;
            BaseAction *action;
            if (data == "customer")
            {
                string name, type;
                int distance, orders;
                stream >> name >> type >> distance >> orders;
                action = new AddCustomer(name, type, distance, orders);
                action->act(*this);
                
            }
            else
            {
                int arg;
                stream >> arg;
                if (data == "order")
                {
                    action = new AddOrder(arg);
                }
                else if (data == "step")
                {
                    action = new SimulateStep(arg);
                }
                else if (data == "log")
                {
                    action = new PrintActionsLog();
                }
                else if (data == "orderStatus")
                {
                    action = new PrintOrderStatus(arg);
                }
                else if (data == "volunteerStatus")
                {
                    action = new PrintVolunteerStatus(arg);
                }
                else if (data == "customerStatus")
                {
                    action = new PrintCustomerStatus(arg);
                }
                else if (data == "close")
                {
                    action = new Close();
                }
                else if (data == "backup")
                {
                    action = new BackupWareHouse();
                }
                else if (data == "restore")
                {
                    action = new RestoreWareHouse();
                }
                else
                {
                    std::cerr << "invalid command: " << data << std::endl;
                    continue;
                }
                action->act(*this);
             
            }
               addAction(action);
        }
    }
}

void WareHouse::addOrder(Order *order)
{
    pendingOrders.insert(pendingOrders.end(), order);
    this->counterID++;
}

void WareHouse::addAction(BaseAction *action)
{

    actionsLog.insert(actionsLog.end(), action);
}
Customer &WareHouse::getCustomer(int customerId) const
{
    return *customers[customerId];
}
Volunteer &WareHouse::getVolunteer(int volunteerId) const
{
    return *volunteers[volunteerId];
}
Order &WareHouse::getOrder(int orderId) const
{
    bool found = false;
    for (unsigned int i = 0; i < pendingOrders.size() && found != true; i++)
    {
        if (pendingOrders[i]->getId() == orderId)
        {
            found = true;
            return *pendingOrders[i];
        }
    }
    for (unsigned int i = 0; i < inProcessOrders.size() && found != true; i++)
    {
        if (inProcessOrders[i]->getId() == orderId)
        {
            found = true;
            return *inProcessOrders[i];
        }
    }
    for (unsigned int i = 0; i < completedOrders.size() && found != true; i++)
    {
        if (completedOrders[i]->getId() == orderId)
        {
            found = true;
            return *completedOrders[i];
        }
    }
    Order *o = new Order(-1, -1, -1);
    return *o;
}

const vector<BaseAction *> &WareHouse::getActions() const
{
    return actionsLog;
}
void WareHouse::close()
{
    isOpen = false;
}
void WareHouse::open()
{
    isOpen = true;
}
vector<Volunteer *>& WareHouse::getVol() // returns volunteers vector
{
    return volunteers;
}
vector<Order *>& WareHouse::getPen() // returns pendingOrders vector
{
    return pendingOrders;
}
vector<Order *>& WareHouse::getinProc() // returns  inProcessOrders vector
{
    return inProcessOrders;
}
vector<Order *>& WareHouse::getComp()
{ // return completedOrders vector
    return completedOrders;
}
vector<Customer *>& WareHouse::getCus()
{ // return cusromers vector
    return customers;
}
int WareHouse::getcounterID()
{ // returns order  counterID
    return counterID;
}
void WareHouse::addcustomer(Customer *Customer)
{ // add customer to the customers vector
    customers.insert(customers.end(), Customer);
    this->customerCounter++;
}

int WareHouse::getcustomercount()
{ // returns customerCounter
    return customerCounter;
}


void WareHouse::cleanWarehouse(){
    for(unsigned int i = 0; i < actionsLog.size(); i++){
        delete actionsLog[i];
        actionsLog[i] = nullptr;
    }
    actionsLog.clear();
    for(unsigned int i = 0; i < volunteers.size(); i++){
        delete volunteers[i];
        volunteers[i] = nullptr;
    }
    volunteers.clear();
    for(unsigned int i = 0; i < pendingOrders.size(); i++){
        delete pendingOrders[i];
        pendingOrders[i] = nullptr;
    }
    pendingOrders.clear();
    
    for(unsigned int i = 0; i < inProcessOrders.size(); i++){
        delete inProcessOrders[i];
        inProcessOrders[i] = nullptr;
    }
    inProcessOrders.clear();
    for(unsigned int i = 0; i < completedOrders.size(); i++){
        delete completedOrders[i];
        completedOrders[i] = nullptr;
    }
    completedOrders.clear();
    for(unsigned int i = 0; i < customers.size(); i++){
        delete customers[i];
        customers[i] = nullptr;
    }
    customers.clear();
}

void WareHouse::deepCopy(const WareHouse &other){
    isOpen = other.isOpen;
    customerCounter = other.customerCounter;
    volunteerCounter = other.volunteerCounter;
    counterID = other.counterID;
    for(unsigned int i = 0; i < other.actionsLog.size(); i++){
        actionsLog.push_back(other.actionsLog[i]->clone());
    }

    for(unsigned int i = 0; i < other.volunteers.size(); i++){
        volunteers.push_back(other.volunteers[i]->clone());
    }

    for(unsigned int i = 0; i < other.pendingOrders.size(); i++){
        pendingOrders.push_back(other.pendingOrders[i]->clone());
    }

    for(unsigned int i = 0; i < other.inProcessOrders.size(); i++){
        inProcessOrders.push_back(other.inProcessOrders[i]->clone());
    }

    for(unsigned int i = 0; i < other.completedOrders.size(); i++){
        completedOrders.push_back(other.completedOrders[i]->clone());
    }

    for(unsigned int i = 0; i < other.customers.size(); i++){
        customers.push_back(other.customers[i]->clone());
    }

}
WareHouse::~WareHouse()
{
    this->cleanWarehouse();
}

// copy constructor
WareHouse::WareHouse(WareHouse &other) : isOpen(other.isOpen), actionsLog(), volunteers(), pendingOrders(), inProcessOrders(), completedOrders(), customers(), customerCounter(other.customerCounter),
                                         volunteerCounter(other.volunteerCounter), counterID(other.counterID)
{
    deepCopy(other);
}

// move constructor
WareHouse::WareHouse(WareHouse &&other):isOpen(other.isOpen), actionsLog(), volunteers(), pendingOrders(), inProcessOrders(), completedOrders(), customers(), customerCounter(other.customerCounter),
                                         volunteerCounter(other.volunteerCounter), counterID(other.counterID)
{
    deepCopy(other);
    other.cleanWarehouse();
}
// done
// copy assignment operator
WareHouse &WareHouse::operator=(const WareHouse &other)
{
    if(this != &other){
        
        cleanWarehouse();
        deepCopy(other);
    }
    return *this;
}

// move assignment operator
WareHouse &WareHouse::operator=(WareHouse &&other)
{
    if(this != &other){
        cleanWarehouse();
        deepCopy(other);
        other.cleanWarehouse();
    }
    return *this;
}

void WareHouse::setIsopen(bool close){
    isOpen = close;
}
