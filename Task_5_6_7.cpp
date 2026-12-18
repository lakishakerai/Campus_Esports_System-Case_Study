#include <iostream>
#include <fstream>
using namespace std;

class Visitor
{
    private:
    
        string name;
        int id;
        double amountPaid;
        
    public:
    
        Visitor(string visitorName, int visitorId, double paid)
        {
            name = visitorName;
            id = visitorId;
            amountPaid = paid;
        }
        
        bool payAmount(double amount)
        {
            double due = calculateFee() - amountPaid;

            if(amount <= 0 || amount > due)
            {
                cout << "\nInvalid payment amount";
                return false;
            }

            amountPaid = amountPaid + amount;

            cout << "\nPayment successful";
            return true;
        }

        string getName()
        {
            return name;
        }

        int getId()
        {
            return id;
        }

        double getAmountPaid()
        {
            return amountPaid;
        }
    
        virtual double calculateFee()
        {
            return 0;
        }
        
        virtual char getPassType()
        {
            return ' ';
        }
        virtual int getDays()
        {
            return 0;
        }
        
    ~Visitor()
    {
        cout << "\nVisitor record closed.";
    }
};

class DayPassVisitor : public Visitor
{
    private:
    
        int days;

    public:
    
        DayPassVisitor(string visitorName, int visitorId, double paid, int totalDays): Visitor(visitorName, visitorId, paid)
        {
            days = totalDays;
        }

        int getDays() override
        {
            return days;
        }
        
        char getPassType() override
        {
            return 'D';
        }

        double calculateFee() override
        {
            return days * 300;
        }
};

class AllAccessVisitor : public Visitor
{
    public:
        AllAccessVisitor(string visitorName, int visitorId, double paid): Visitor(visitorName, visitorId, paid)
        {
        }

        char getPassType() override
        {
            return 'A';
        }

        double calculateFee() override
        {
            return 799;
        }
};

int main()
{
    Visitor* visitors[10];
    int visitorCount = 0;
    int choice;
    
    ifstream file("passes.txt");

char passType;
string visitorName;
int visitorId;
int days;
double paid;

    while(visitorCount < 10 && (file >> passType >> visitorId >> visitorName >> days >> paid))
    {
        if(passType == 'D')
        {
            visitors[visitorCount] = new DayPassVisitor(visitorName, visitorId, paid, days);
        }
        else
        {
            visitors[visitorCount] = new AllAccessVisitor(visitorName, visitorId, paid);
        }

        visitorCount++;
    }

    file.close();
    
    do
    {
        cout << "\n\n===== CAMPUS CLASH 2026 =====";
        cout << "\n1. Add Day Pass Visitor";
        cout << "\n2. Add All-Access Visitor";
        cout << "\n3. Show All Visitors";
        cout << "\n4. Receive Payment";
        cout << "\n5. Save & Exit";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
            {
                string visitorName;
                int days;
                double paid;
                
                if(visitorCount >= 10)
                {
                    cout << "\nVisitor limit is full!";
                    break;
                }

                cout << "\nEnter visitor name: ";
                cin >> visitorName;

                cout << "Enter number of days (1-3): ";
                cin >> days;

                cout << "Enter amount paid: ";
                cin >> paid;

                visitors[visitorCount] = new DayPassVisitor(visitorName, visitorCount + 1, paid, days);

                visitorCount++;

                cout << "\nDay Pass visitor added successfully!";
                break;
            }

            case 2:
            {
                string visitorName;
                double paid;
                
                if(visitorCount >= 10)
                {
                    cout << "\nVisitor limit is full!";
                    break;
                }

                cout << "\nEnter visitor name: ";
                cin >> visitorName;

                cout << "Enter amount paid: ";
                cin >> paid;

                visitors[visitorCount] = new AllAccessVisitor(visitorName, visitorCount + 1, paid);

                visitorCount++;

                cout << "\nAll-Access visitor added successfully!";
                break;
            }
            
            case 3:
            {
                double totalFee = 0;
                double totalPaid = 0;
                double totalDue = 0;

                for(int i = 0; i < visitorCount; i++)
                {
                    double fee = visitors[i]->calculateFee();
                    double paid = visitors[i]->getAmountPaid();
                    double due = fee - paid;

                    cout << "\nID: " << visitors[i]->getId();
                    cout << "\nName: " << visitors[i]->getName();
                    cout << "\nPass Type: " << visitors[i]->getPassType();
                    cout << "\nFee: " << fee;
                    cout << "\nPaid: " << paid;
                    cout << "\nDue: " << due;

                    totalFee = totalFee + fee;
                    totalPaid = totalPaid + paid;
                    totalDue = totalDue + due;

                    cout << "\n-------------------";
                }

                cout << "\nTotal Fee: " << totalFee;
                cout << "\nTotal Paid: " << totalPaid;
                cout << "\nTotal Due: " << totalDue;

                break;
            }
            
            case 4:
            {
                int searchId;
                double payment;

                cout << "\nEnter Visitor ID: ";
                cin >> searchId;

                int found = 0;

                for(int i = 0; i < visitorCount; i++)
                {
                    if(visitors[i]->getId() == searchId)
                    {
                        cout << "Enter payment amount: ";
                        cin >> payment;

                        visitors[i]->payAmount(payment);
                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    cout << "\nVisitor not found!";
                }

                break;
            }
            
            case 5:
            {
                ofstream file("passes.txt");

                for(int i = 0; i < visitorCount; i++)
                {
                    file << visitors[i]->getPassType() << " "
                     << visitors[i]->getId() << " "
                     << visitors[i]->getName() << " "
                     << visitors[i]->getDays() << " "
                     << visitors[i]->getAmountPaid() << endl;
                }

                file.close();
                break;
            }
        }

    }while(choice != 5);

    return 0;
}