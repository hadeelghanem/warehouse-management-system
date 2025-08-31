#include "../include/Action.h"
#include <string>

extern WareHouse *backup;

BaseAction::BaseAction() : errorMsg(""), status(ActionStatus::ERROR) {}
ActionStatus BaseAction::getStatus() const
{
    return status;
}

string BaseAction::toStringStatus()
{
    if (status == ActionStatus::ERROR)
    {
        return "ERROR";
    }
    if (status == ActionStatus::COMPLETED)
    {
        return "COMPLETED";
    }
    return "";
}

void BaseAction::complete()
{
    status = ActionStatus::COMPLETED;
}
void BaseAction::error(string errorMsg)
{
    status = ActionStatus::ERROR;
    this->errorMsg = errorMsg;
    std::cout << "Error: " + errorMsg << std::endl;
}
string BaseAction::getErrorMsg() const
{
    return errorMsg;
}

SimulateStep::SimulateStep(int numOfSteps) : numOfSteps(numOfSteps) {}

void SimulateStep::act(WareHouse &wareHouse)
{
    vector<Order *> &comp = wareHouse.getComp();
    vector<Order *> &pens = wareHouse.getPen();
    vector<Order *> &procs = wareHouse.getinProc();
    vector<Volunteer *> &vol = wareHouse.getVol();
    
    for (int i = 0; i < numOfSteps; i++)
    {
      
        for (unsigned int j = 0; j < pens.size(); j++)
        {
            bool found=false; //false until we find a volunteer that can take the order

           for (unsigned int m = 0; m < vol.size() && found==false ; m++) //look for a volunteer to take the order
                {
                   
                    if (vol[m]->canTakeOrder(*pens[j]) == true)
                    {

                        found=true; //if the vol can take order is true, we found a vol to proc the order!
                        vol[m]->acceptOrder(*pens[j]);
                        if(pens[j]->getStatus()==OrderStatus::PENDING){
                            pens[j]->setStatus(OrderStatus::COLLECTING);
                            pens[j]->setCollectorId(vol[m]->getId()); 
                            procs.push_back(pens[j]);
                            pens.erase(pens.begin() + j);
                            j--; //we reduce j by 1 because when we earse the volunteeer vector size is smaller by 1 now 
                            //we do this to itterate the right number of times on the vector
                        }
                        else if(pens[j]->getStatus()==OrderStatus::COLLECTING){
                            if(wareHouse.getCustomer(pens[j]->getCustomerId()).getCustomerDistance()<vol[m]->helpfunc()){
                                //if the pending order is collecting and in this step get handed to a driver and the drivers per step is 
                                //bigger than the customers distance after this step the order is delivered and copleted
                               pens[j]->setStatus(OrderStatus::COMPLETED); 
                               comp.insert(comp.end(), pens[j]);
                            }
                            else{
                                pens[j]->setStatus(OrderStatus::DELIVERING);
                                procs.push_back(pens[j]);
                            }
                            pens[j]->setDriverId(vol[m]->getId());
                            pens.erase(pens.begin() + j);
                            j--;
                        }
                     
                    }
                }
        }
        for (auto volunteer : vol)
        {
            volunteer->step(); //do a step
        }
         for (unsigned int j = 0; j < procs.size(); j++) //now after the step we check proc orders need to go to the next step 
        {

            for (auto volunteer : vol)
            {
                if (j < 0 ) {
                    break;
                }
                if (volunteer->getCompletedOrderId() == procs[j]->getId() && procs[j]->getStatus()==OrderStatus::COLLECTING)
                {
                    pens.push_back(procs[j]);
                    procs.erase(procs.begin() + j);
                    j--;
                    break;

                }
                else if (volunteer->getCompletedOrderId() == procs[j]->getId() && procs[j]->getStatus()==OrderStatus::DELIVERING)
                {   
                    procs[j]->setStatus(OrderStatus:: COMPLETED);
                    comp.insert(comp.end(), procs[j]);
                    procs.erase(procs.begin() + j);
                    j--;
                    break;

                }
            }
        }
 
        for(unsigned int j = 0; j < vol.size(); j++){ //if the vol reached his max orders we delete him
            if(vol[j]->hasOrdersLeft()==false && !vol[j]->isBusy()){
                Volunteer* v = vol[j];
                vol.erase(vol.begin() + j);
                delete v;
                v = nullptr;
                j--;
            }
        }
   
    }
    complete();   
}

std::string SimulateStep::toString() const
{
    return "simulateStep " + std::to_string(numOfSteps);
}
SimulateStep *SimulateStep::clone() const
{
    return new SimulateStep(*this);
}

AddOrder::AddOrder(int id) : customerId(id), exs(false), output("") {}

void AddOrder::act(WareHouse &wareHouse)
{
    for (unsigned int i = 0; i < wareHouse.getCus().size() && exs != true; i++)
    {
        if (customerId == wareHouse.getCus()[i]->getId())
        {
            if (wareHouse.getCus()[i]->canMakeOrder())
            {
                exs = true;
            }
            break;
        }
    }
    if (exs)
    {
        Order *order = new Order(wareHouse.getcounterID(),
                                 customerId, wareHouse.getCustomer(customerId).getCustomerDistance());
        wareHouse.addOrder(order);
        wareHouse.getCustomer(customerId).addOrder(order->getId());
        complete();
        output = "order ID: " + std::to_string(order->getId()) + "customer ID :" + std::to_string(customerId) +
                 "distance" + std::to_string(order->getDis());
    }
    else
    {
        error("Cannot place this order");
    }
}

string AddOrder::toString() const
{
    return "order " + std::to_string(customerId);
}
AddOrder *AddOrder::clone() const
{
    return new AddOrder(*this);
}

CustomerType cusT(string customerType)
{
    if (customerType == "soldier"){
        return CustomerType::Soldier;
        }
    else
        return CustomerType::Civilian;
}

AddCustomer::AddCustomer(const string &customerName, const string &customerType, int distance, int maxOrders)
    : customerName(customerName), customerType(cusT(customerType)), distance(distance), maxOrders(maxOrders) {}

void AddCustomer::act(WareHouse &wareHouse)
{

    if (customerType == CustomerType::Soldier)
    {
        wareHouse.addcustomer(new SoldierCustomer(wareHouse.getcustomercount(), customerName, distance, maxOrders));
    }
    if (customerType == CustomerType::Civilian)
    {
        wareHouse.addcustomer(new CivilianCustomer(wareHouse.getcustomercount(), customerName, distance, maxOrders));
    }
    complete();
}
AddCustomer *AddCustomer::clone() const
{
    return new AddCustomer(*this);
}

string AddCustomer::toString() const
{
    return "customer added"; 
}

PrintOrderStatus::PrintOrderStatus(int id) : orderId(id), output(), exs(false) {}
void PrintOrderStatus::act(WareHouse &wareHouse)
{
    if (0 <= orderId && orderId < wareHouse.getcounterID())
    {
        exs = true;
    }

    if (exs)
    {
        this->output = wareHouse.getOrder(orderId).toStringPrint();
        complete();
        std::cout << output << std::endl;
    }
    else
    {
        error("Order doesn't exist");
    }
}

PrintOrderStatus *PrintOrderStatus::clone() const
{
    return new PrintOrderStatus(*this);
}
string PrintOrderStatus::toString() const
{
    return "orderStatus " + std::to_string(orderId);
}

PrintCustomerStatus::PrintCustomerStatus(int customerId) : customerId(customerId), ordersId(), exs(false), output() {}

void PrintCustomerStatus::act(WareHouse &wareHouse)
{
    for (Customer *customer : wareHouse.getCus())
    {
        if (customerId == customer->getId())
        {
            exs = true;
        }
    }
    if (exs == true)
    {
        string orderid;
        string orderstatus;
        std::cout << "CustomerID " << std::to_string(static_cast<int>(customerId)) << std::endl;
        this->ordersId = wareHouse.getCustomer(customerId).getOrdersIds();
        for (auto id : ordersId)
        {
            orderid = std::to_string(static_cast<int>(id));
            orderstatus = wareHouse.getOrder(id).toString();
            output = "OrderId: " + orderid + '\n' + "OrderStatus: " + orderstatus;
            std::cout << output << std::endl;
        }
        std::cout << "numOrdersLeft " << (static_cast<int>(wareHouse.getCustomer(customerId).getnumOrdersLeft())) << std::endl;

        complete();
    }

    else
    {
        error("Customer doesn't exist");
    }
}
PrintCustomerStatus *PrintCustomerStatus::clone() const
{
    return new PrintCustomerStatus(*this);
}
string PrintCustomerStatus::toString() const
{
    return "customerStatus " + std::to_string(customerId);
}

PrintVolunteerStatus::PrintVolunteerStatus(int id) : volunteerId(id), output(), exs(false) {}

void PrintVolunteerStatus::act(WareHouse &wareHouse)
{
    for (unsigned int i = 0; i <= wareHouse.getVol().size() && exs == false; i++)
    {
        if (volunteerId == wareHouse.getVol()[i]->getId())
        {
            exs = true;
        }
    }
    if (exs == true)
    {
        complete();
        this->output = wareHouse.getVolunteer(volunteerId).toStringPrint();
        std::cout << output << std::endl;
    }
    else
    {
        error("Volunteer doesn't exist");
    }
}

PrintVolunteerStatus *PrintVolunteerStatus::clone() const
{
    return new PrintVolunteerStatus(*this);
}

string PrintVolunteerStatus::toString() const
{
    return "volunteerStatus " + std::to_string(volunteerId);
}

PrintActionsLog::PrintActionsLog() : status(), output("") {}
void PrintActionsLog::act(WareHouse &wareHouse)
{
    for (unsigned int i = 0; i < wareHouse.getActions().size(); i++)
    {

        if (wareHouse.getActions()[i]->getStatus() == ActionStatus ::ERROR)
        {
            std::cout << wareHouse.getActions()[i]->toString() << " "
                      << "ERROR" << std::endl;
        }
        if (wareHouse.getActions()[i]->getStatus() == ActionStatus ::COMPLETED)
        {
            std::cout << wareHouse.getActions()[i]->toString() << " "
                      << "COMPLETED" << std::endl;
        }
    }
    complete();
}
PrintActionsLog *PrintActionsLog::clone() const
{
    return new PrintActionsLog(*this);
}
string PrintActionsLog::toString() const
{

    return "log";
}

Close::Close() : output("") {}

void Close::act(WareHouse &wareHouse)
{

    for (unsigned int i = 0; i < wareHouse.getPen().size(); i++)
    {
        output = output + "OrderID: " + std::to_string(static_cast<int>(wareHouse.getPen()[i]->getId())) + ", CustomerID: " + std::to_string(static_cast<int>(wareHouse.getPen()[i]->getCustomerId())) + ", Status: " + wareHouse.getPen()[i]->toString() + '\n';
    }
    for (unsigned int i = 0; i < wareHouse.getinProc().size(); i++)
    {
        output = output + "OrderID: " + std::to_string(static_cast<int>(wareHouse.getinProc()[i]->getId())) + ", CustomerID: " + std::to_string(static_cast<int>(wareHouse.getinProc()[i]->getCustomerId())) + ", Status: " + wareHouse.getinProc()[i]->toString() + '\n';
    }

    for (unsigned int i = 0; i < wareHouse.getComp().size(); i++)
    { // Print all orders with their status
        output = output + "OrderID:" + std::to_string(static_cast<int>(wareHouse.getComp()[i]->getId())) + ", CustomerID: " + std::to_string(static_cast<int>(static_cast<int>(wareHouse.getComp()[i]->getCustomerId()))) + ", Status: " + wareHouse.getComp()[i]->toString() + '\n';
    }

    std::cout << output << std::endl;
    wareHouse.setIsopen(false);
    // Close the warehouse
}

Close *Close::clone() const
{
    return new Close(*this);
}

string Close::toString() const
{
    return "Colse";
}

BackupWareHouse::BackupWareHouse() {}
void BackupWareHouse::act(WareHouse &wareHouse)
{
    if(backup !=nullptr)
    {
        delete backup; 
    }
    backup = new WareHouse(wareHouse);
    complete();
}
BackupWareHouse *BackupWareHouse::clone() const
{
    return new BackupWareHouse(*this);
}
string BackupWareHouse::toString() const
{
    return "backup";
}

RestoreWareHouse::RestoreWareHouse() {}
void RestoreWareHouse::act(WareHouse &wareHouse)
{
    if (backup == nullptr)
    {
        std::cout << "Error: No backup available" << std::endl;
    }
    else
    {
        wareHouse = *backup;
       
    }
     complete();
}
RestoreWareHouse *RestoreWareHouse::clone() const
{
    return new RestoreWareHouse(*this);
}
string RestoreWareHouse::toString() const
{
    return "restore";
}
