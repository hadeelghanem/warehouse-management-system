#include "../include/Volunteer.h"
#include <string>
#include <iostream>

Volunteer::Volunteer(int id, const string &name) : completedOrderId(NO_ORDER), activeOrderId(NO_ORDER), id(id), name(name){}

Volunteer::~Volunteer()
{
}

int Volunteer::getId() const
{
    return id;
}
const string &Volunteer::getName() const
{
    return name;
}
int Volunteer::getActiveOrderId() const
{
    return activeOrderId;
}
int Volunteer::getCompletedOrderId() const
{
    return completedOrderId;
}
bool Volunteer::isBusy() const
{ // Signal whether the volunteer is currently processing an order
    return (activeOrderId != NO_ORDER);
}



CollectorVolunteer::CollectorVolunteer(int id, const string &name, int coolDown) : Volunteer(id, name),
                                                                                   coolDown(coolDown), timeLeft(0) {}

CollectorVolunteer *CollectorVolunteer::clone() const
{
    return new CollectorVolunteer(*this);
}
int CollectorVolunteer::helpfunc() const{
    return -1;
}

void CollectorVolunteer::step()
{
    bool dec = decreaseCoolDown();
    if(dec==true){
        completedOrderId=activeOrderId;
        activeOrderId=NO_ORDER;
    }
}
int CollectorVolunteer::getCoolDown() const
{
    return coolDown;
}
int CollectorVolunteer::getTimeLeft() const
{
    return timeLeft;
}
bool CollectorVolunteer::decreaseCoolDown() // Decrease timeLeft by 1,return true if timeLeft=0,false otherwise
{
    timeLeft--;
    if(timeLeft==0){
        return true;
    }
    else{
        return false;
    }
}
bool CollectorVolunteer::hasOrdersLeft() const
{
    return true;
   
}
bool CollectorVolunteer::canTakeOrder(const Order &order) const
{
    return !isBusy() && order.getStatus() == OrderStatus::PENDING;
}
void CollectorVolunteer::acceptOrder(const Order &order)
{
    // Prepare for new order(Reset activeOrderId,TimeLeft,DistanceLeft,OrdersLeft depends on the volunteer type)
  
    activeOrderId = order.getId();
    timeLeft = coolDown;
}
string CollectorVolunteer::toString() const
{
    return "Collector Volunteer ID:" + std::to_string(getId()) + "Volunteer name is:" + getName();
}
string CollectorVolunteer::toStringPrint()
{
     string output;
    if (isBusy()==true)
    {
        output = "VolunteerId:"+ std::to_string(getId()) + '\n'+ "isBusy: True"+ '\n'+
        "OrderId:"+ std::to_string(getActiveOrderId())+'\n'+ "TimeLeft:"+  std::to_string(getTimeLeft())
        +'\n'+"OrdersLeft: No Limit";
    }
    else
    {
        output = "VolunteerId:"+ std::to_string(getId()) + '\n'+ "isBusy: False"+ '\n'+
        "OrderId: None" +'\n'+ "TimeLeft: None" +'\n'+"OrdersLeft: No Limit";
    }
    return output;
}
LimitedCollectorVolunteer::LimitedCollectorVolunteer(int id, const string &name, int coolDown, int maxOrders) : CollectorVolunteer(id, name, coolDown), maxOrders(maxOrders), ordersLeft(maxOrders) {}

LimitedCollectorVolunteer *LimitedCollectorVolunteer::clone() const
{
    return new LimitedCollectorVolunteer(*this);
}
int LimitedCollectorVolunteer::helpfunc() const{
    return -1;
}

bool LimitedCollectorVolunteer::hasOrdersLeft() const
{
    return ordersLeft > 0;
}
bool LimitedCollectorVolunteer::canTakeOrder(const Order &order) const
{
    return (ordersLeft > 0) && !isBusy()  && order.getStatus() == OrderStatus::PENDING;
}
void LimitedCollectorVolunteer::acceptOrder(const Order &order)
{
    if (canTakeOrder(order)==true)
    {
        CollectorVolunteer::acceptOrder(order);
        ordersLeft--;
    }
}

int LimitedCollectorVolunteer::getMaxOrders() const
{
    return maxOrders;
}
int LimitedCollectorVolunteer::getNumOrdersLeft() const
{
    return ordersLeft;
}

string LimitedCollectorVolunteer::toString() const
{
    return "LimitedCollectorVolunteer ID:" + std::to_string(getId()) +
           "Volunteer name is:" + getName();
}

string LimitedCollectorVolunteer::toStringPrint()
{
     string output;
    if (isBusy()==true)
    {
        output = "VolunteerId:"+ std::to_string(getId()) + '\n'+ "isBusy: True"+ '\n'+
        "OrderId:"+ std::to_string(getActiveOrderId())+'\n'+ "TimeLeft:"+  std::to_string(getTimeLeft())
        +'\n'+"OrdersLeft:" + std::to_string(getNumOrdersLeft());
    }
    else
    {
        output = "VolunteerId:"+ std::to_string(getId()) + '\n'+ "isBusy: False"+ '\n'+
        "OrderId: None" +'\n'+ "TimeLeft: None" +'\n'+"OrdersLeft:"+ std::to_string(getNumOrdersLeft());
    }
    return output;
}

DriverVolunteer::DriverVolunteer(int id, const string &name, int maxDistance, int distancePerStep) : Volunteer(id, name),
                                                                                                     maxDistance(maxDistance), distancePerStep(distancePerStep), distanceLeft(0) {}

DriverVolunteer *DriverVolunteer::clone() const
{
    return new DriverVolunteer(*this);
}

int DriverVolunteer::getDistanceLeft() const
{
    return distanceLeft;
}
int DriverVolunteer::helpfunc() const{
    return distancePerStep;
}
int DriverVolunteer::getMaxDistance() const
{
    return maxDistance;
}
int DriverVolunteer::getDistancePerStep() const
{
    return distancePerStep;
}

bool DriverVolunteer::decreaseDistanceLeft() // Decrease distanceLeft by distancePerStep,return true if distanceLeft<=0,false otherwise
{
   distanceLeft=distanceLeft-distancePerStep;
    if(distanceLeft<=0){
        distanceLeft=0;
        return true;
    }
    else{
        return false ;
    }
}

bool DriverVolunteer::hasOrdersLeft() const
{
    return true;
}
bool DriverVolunteer::canTakeOrder(const Order &order) const // Signal if the volunteer is not busy and the order is within the maxDistance
{
    return !isBusy() && (order.getDis() <= maxDistance) && order.getStatus() == OrderStatus::COLLECTING;
}
void DriverVolunteer::acceptOrder(const Order &order) // Assign distanceLeft to order's distance
{
    if(isBusy()==false){
    activeOrderId = order.getId();
    distanceLeft = order.getDis();
    }
}
void DriverVolunteer::step() // Decrease distanceLeft by distancePerStep
{
   bool dec =decreaseDistanceLeft();
    if(dec==true){
        
           completedOrderId = activeOrderId;
           activeOrderId=NO_ORDER;
    }
    
}
string DriverVolunteer::toString() const
{
    return "Driver Volunteer ID:" + std::to_string(getId()) +
           "Volunteer name is:" + getName();
}
string DriverVolunteer::toStringPrint()
{
    string output;
    if (isBusy()==true)
    {
        output = "VolunteerId:"+ std::to_string(getId()) + '\n'+ "isBusy: True"+ '\n'+
        "OrderId:"+ std::to_string(getActiveOrderId())+'\n'+ "TimeLeft:"+  std::to_string(getDistanceLeft())
        +'\n'+"OrdersLeft: No Limit";
    }
    else
    {
        output = "VolunteerId:"+ std::to_string(getId()) + '\n'+ "isBusy: False"+ '\n'+
        "OrderId: None" +'\n'+ "TimeLeft: None" +'\n'+"OrdersLeft: No Limit";
    }
    return output;
}

LimitedDriverVolunteer::LimitedDriverVolunteer(int id, const string &name, int maxDistance, int distancePerStep, int maxOrders) : DriverVolunteer(id, name, maxDistance, distancePerStep), maxOrders(maxOrders), ordersLeft(maxOrders) {}
LimitedDriverVolunteer *LimitedDriverVolunteer::clone() const
{
    return new LimitedDriverVolunteer(*this);
}
int LimitedDriverVolunteer::getMaxOrders() const
{
    return maxOrders;
}
int LimitedDriverVolunteer::helpfunc() const{
    return getDistancePerStep();
}
int LimitedDriverVolunteer::getNumOrdersLeft() const
{
    return ordersLeft;
}
bool LimitedDriverVolunteer::hasOrdersLeft() const
{
    return ordersLeft > 0;
}
bool LimitedDriverVolunteer::canTakeOrder(const Order &order) const // Signal if the volunteer is not busy, the order is within the maxDistance.
{
    return ordersLeft > 0 && DriverVolunteer::canTakeOrder(order);
}
void LimitedDriverVolunteer::acceptOrder(const Order &order) // Assign distanceLeft to order's distance and decrease ordersLeft
{
    if (canTakeOrder(order) == true)
    {
        DriverVolunteer::acceptOrder(order);
        ordersLeft--;
    }
}


string LimitedDriverVolunteer::toString() const
{
    return "LimitedDriverVolunteer ID:" + std::to_string(getId()) + "Volunteer name is:" + getName();
}
string LimitedDriverVolunteer::toStringPrint()
{
    

     string output;
    if (isBusy()==true)
    {
        output = "VolunteerId:"+ std::to_string(getId()) + '\n'+ "isBusy: True"+ '\n'+
        "OrderId:"+ std::to_string(getActiveOrderId())+'\n'+ "TimeLeft:"+  std::to_string(getDistanceLeft())
        +'\n'+"OrdersLeft:" + std::to_string(getNumOrdersLeft());
    }
    else
    {
        output = "VolunteerId:"+ std::to_string(getId()) + '\n'+ "isBusy: False"+ '\n'+
        "OrderId: None" +'\n'+ "TimeLeft: None" +'\n'+"OrdersLeft:"+ std::to_string(getNumOrdersLeft());
    }
    return output;
}