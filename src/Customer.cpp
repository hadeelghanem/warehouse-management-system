#include "../include/Customer.h"
#include <string>
#include <iostream>

Customer::Customer(int id, const string &name, int locationDistance, int maxOrders)
    : id(id), name(name), locationDistance(locationDistance), maxOrders(maxOrders), ordersId() {}
const string &Customer::getName() const
{
    return name;
}
int Customer::getId() const
{
    return id;
}
int Customer::getCustomerDistance() const
{
    return locationDistance;
}
int Customer::getMaxOrders() const
{
    return maxOrders;
} // Returns maxOrders
int Customer::getNumOrders() const
{
    return ordersId.size();
} // Returns num of orders the customer has made so far
int Customer::getnumOrdersLeft()
{
    return maxOrders - this->getNumOrders();
}
bool Customer::canMakeOrder() const
{
    if (ordersId.size() == (unsigned int)maxOrders)
    {
        return false;
    }
    else
    {
        return true;
    }
} // Returns true if the customer didn't reach max orders
const vector<int> &Customer::getOrdersIds() const
{
    return this->ordersId;
}
int Customer::addOrder(int orderId)
{

    if (canMakeOrder() == true)
    {
        ordersId.push_back(orderId);
        return orderId;
    }
    else
    {
        return -1;
    }
}

// SoldierCustomer class implementation
SoldierCustomer::SoldierCustomer(int id, const string &name, int locationDistance, int maxOrders)
    : Customer(id, name, locationDistance, maxOrders) {}

SoldierCustomer *SoldierCustomer::clone() const
{
    return new SoldierCustomer(*this);
}

// CivilianCustomer class implementation
CivilianCustomer::CivilianCustomer(int id, const string &name, int locationDistance, int maxOrders)
    : Customer(id, name, locationDistance, maxOrders) {}

CivilianCustomer *CivilianCustomer::clone() const
{
    return new CivilianCustomer(*this);
}