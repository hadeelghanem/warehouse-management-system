#pragma once
#include <string>
#include <vector>
#include "WareHouse.h"
#include <iostream>

using std::string;
using std::vector;

class WareHouse;
enum class ActionStatus{
    COMPLETED, ERROR
};

enum class CustomerType{
    Soldier, Civilian
};


class BaseAction{
    public:
        BaseAction();
        virtual ~BaseAction() = default;
        ActionStatus getStatus() const;
        string toStringStatus();
        virtual void act(WareHouse& wareHouse)=0;
        virtual string toString() const=0;
        virtual BaseAction* clone() const=0;

    protected:
        void complete();
        void error(string errorMsg);
        string getErrorMsg() const;

    private:
        string errorMsg;
        ActionStatus status;
};

class SimulateStep : public BaseAction {

    public:
        SimulateStep(int numOfSteps);
        ~SimulateStep() = default;
        void act(WareHouse &wareHouse) override;
        std::string toString() const override;
        SimulateStep *clone() const override;

    private:
        const int numOfSteps;

};

class AddOrder : public BaseAction {
    public:
        AddOrder(int id);
        ~AddOrder() = default;
        void act(WareHouse &wareHouse) override;
        string toString() const override;
        AddOrder *clone() const override;
    private:
        const int customerId;
        bool exs; //we init this var with false until we find the customer we change it to true
        string output;
};


class AddCustomer : public BaseAction {
    public:
        AddCustomer(const string &customerName, const string &customerType, int distance, int maxOrders);
        ~AddCustomer() = default;
        void act(WareHouse &wareHouse) override;
        AddCustomer *clone() const override;
        string toString() const override;
    private:
        const string customerName;
        const CustomerType customerType;
        const int distance;
        const int maxOrders;
};



class PrintOrderStatus : public BaseAction {
    public:
        PrintOrderStatus(int id);
        ~PrintOrderStatus() = default;
        void act(WareHouse &wareHouse) override;
        PrintOrderStatus *clone() const override;
        string toString() const override;
    private:
        const int orderId;
        string output;
        bool exs; //we init this var with false until we find the order we change it to true
        
};

class PrintCustomerStatus: public BaseAction {
    public:
        PrintCustomerStatus(int customerId);
        ~PrintCustomerStatus() = default;
        void act(WareHouse &wareHouse) override;
        PrintCustomerStatus *clone() const override;
        string toString() const override;
    private:
        const int customerId;
        vector<int>  ordersId;
        bool exs; //we init this var with false until we find the customer we change it to true
        string output;
};


class PrintVolunteerStatus : public BaseAction {
    public:
        PrintVolunteerStatus(int id);
        ~PrintVolunteerStatus() = default;
        void act(WareHouse &wareHouse) override;
        PrintVolunteerStatus *clone() const override;
        string toString() const override;
    private:
        const int volunteerId;
        string output;
         bool exs; //we init this var with false until we find the volunteer we change it to true
};


class PrintActionsLog : public BaseAction {
    public:
        PrintActionsLog();
        ~PrintActionsLog() = default;
        void act(WareHouse &wareHouse) override;
        PrintActionsLog *clone() const override;
        string toString() const override;
    private:
    ActionStatus status;
    string output;
};

class Close : public BaseAction {
    public:
        Close();
        ~Close() = default;
        void act(WareHouse &wareHouse) override;
        Close *clone() const override;
        string toString() const override;
    private:
    string output;
};

class BackupWareHouse : public BaseAction {
    public:
        BackupWareHouse();
        ~BackupWareHouse() = default;
        void act(WareHouse &wareHouse) override;
        BackupWareHouse *clone() const override;
        string toString() const override;
    private:
    
};


class RestoreWareHouse : public BaseAction {
    public:
        RestoreWareHouse();
        ~RestoreWareHouse() = default;
        void act(WareHouse &wareHouse) override;
        RestoreWareHouse *clone() const override;
        string toString() const override;
    private:
};