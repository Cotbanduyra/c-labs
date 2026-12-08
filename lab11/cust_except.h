#pragma once

class CustExc{
    public:
    virtual const char* what() const = 0;
};

class IndexOutRange : public CustExc{
    const char* what() const override {return "Trying to acsess out of range";}
};

class EmptyStruct : public CustExc{
    const char* what() const override { return "Trying to acsess empty storage";}
};