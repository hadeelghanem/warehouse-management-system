#include "../include/Order.h"
#include <iostream>

Order::Order(int id, int customerId, int distance) : id(id), customerId(customerId), distance(distance),
                                                     status(OrderStatus::PENDING), collectorId(NO_VOLUNTEER), driverId(NO_VOLUNTEER) {}

int Order::getId() const
{
    return id;
}
int Order::getCustomerId() const
{
    return customerId;
}

void Order::setStatus(OrderStatus status)
{
    this->status = status;
}
void Order::setCollectorId(int collectorId)
{
    this->collectorId = collectorId;
}
void Order::setDriverId(int driverId)
{
    this->driverId = driverId;
}
int Order::getCollectorId() const
{
    return collectorId;
}

int Order::getDriverId() const
{
    return driverId;
}
OrderStatus Order::getStatus() const
{
    return status;
}

string Order::toStringPrint()
{
    string output = "";
    if (status == OrderStatus::PENDING)
    {
        output = "OrderId:"+ std::to_string(getId()) +'\n' + "OrderStatus:" + toString()+ '\n' + "CustomerId:" +
                 std::to_string(getCustomerId())+ '\n' + "Collector: None" + '\n' +"Driver: None";
    }

    if (status == OrderStatus::COLLECTING)
    {
        output = "OrderId:"+ std::to_string(getId()) +'\n' + "OrderStatus:" + toString()+ '\n' + "CustomerId:" +
                 std::to_string(getCustomerId())+ '\n' + "Collector:"+ std::to_string(getCollectorId()) + '\n' +"Driver: None";
        
    }
    if (status == OrderStatus::DELIVERING || status == OrderStatus::COMPLETED)
    {
        output= "OrderId:"+ std::to_string(getId()) +'\n' + "OrderStatus:" + toString()+ '\n' + "CustomerId:" +
                 std::to_string(getCustomerId())+ '\n' + "Collector:"+ std::to_string(getCollectorId())+ '\n' +"Driver:"+std::to_string(getDriverId());
    }
    return output;
}

Order *Order::clone() const
{
    return new Order(*this);
}
const std::string Order::toString() const
{
    if (status == OrderStatus::COLLECTING)
        return "COLLECTING";
    if (status == OrderStatus::COMPLETED)
        return "COMPLETED";
    if (status == OrderStatus::DELIVERING)
        return "DELIVERING";
    if (status == OrderStatus::PENDING)
        return "PENDING";
    return "";
}
int Order::getDis() const
{
    return distance;
}
