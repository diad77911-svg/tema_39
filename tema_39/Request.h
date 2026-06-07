#ifndef REQUEST_H
#define REQUEST_H

#include <string>

class Request {
private:
    static int nextId;          
    int id;                     
    std::string destination;    
    std::string passenger;      
    std::string date;          

public:
    Request(const std::string& dest, const std::string& pass, const std::string& dt);

    int getId() const;
    std::string getDestination() const;
    std::string getPassenger() const;
    std::string getDate() const;

    static void resetCounter();

    void display() const;
};

#endif 