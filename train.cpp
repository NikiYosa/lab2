#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

class TRAIN 
{
private:
    string destination;
    int trainNumber;
    string departureTime;

public:
    TRAIN() : trainNumber(0) {}
    TRAIN(string dest, int num, string time) 
        : destination(dest), trainNumber(num), departureTime(time) {}

    string getDestination() const { return destination; }
    int getTrainNumber() const { return trainNumber; }
    string getDepartureTime() const { return departureTime; }

    void setDestination(const string& dest) { destination = dest; }
    void setTrainNumber(int num) { trainNumber = num; }
    void setDepartureTime(const string& time) { departureTime = time; }

    friend istream& operator>>(istream& in, TRAIN& train) 
    {
        cout << "Enter destination: ";
        getline(in >> ws, train.destination);
        cout << "Enter train number: ";
        in >> train.trainNumber;
        cout << "Enter departure time (HH:MM): ";
        in >> train.departureTime;
        return in;
    }

    friend ostream& operator<<(ostream& out, const TRAIN& train) 
    {
        out << left << setw(20) << train.destination 
            << setw(10) << train.trainNumber 
            << setw(10) << train.departureTime;
        return out;
    }

    bool operator<(const TRAIN& other) const {
        return trainNumber < other.trainNumber;
    }
};

void displayMenu() 
{
    cout << "\n========== MENU ==========\n";
    cout << "1. Add new train\n";
    cout << "2. Edit train record\n";
    cout << "3. Delete train\n";
    cout << "4. Show all trains\n";
    cout << "5. Find train by number\n";
    cout << "6. Add train at specific position\n";
    cout << "7. Exit\n";
    cout << "Choose action: ";
}

int main() 
{
    vector<TRAIN> trains;
    int choice;
    
    do 
    {
        displayMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) 
        {
            case 1: 
            {
                TRAIN newTrain;
                cout << "\n--- Adding new train ---\n";
                cin >> newTrain;
                trains.push_back(newTrain);
                sort(trains.begin(), trains.end());
                cout << "Train added successfully!\n";
                break;
            }
            
            case 2: 
            {
                if (trains.empty()) 
                {
                    cout << "Train list is empty!\n";
                    break;
                }
                
                cout << "\n--- Editing train record ---\n";
                cout << "Enter train number to edit: ";
                int num;
                cin >> num;
                cin.ignore();
                
                bool found = false;
                for (auto& train : trains) 
                {
                    if (train.getTrainNumber() == num) 
                    {
                        cout << "Found train: " << train << endl;
                        cout << "Enter new data:\n";
                        
                        TRAIN updatedTrain;
                        cin >> updatedTrain;
                        train = updatedTrain;
                        
                        sort(trains.begin(), trains.end());
                        cout << "Record updated!\n";
                        found = true;
                        break;
                    }
                }
                
                if (!found) 
                {
                    cout << "Train with number " << num << " not found.\n";
                }
                break;
            }
            
            case 3: 
            {
                if (trains.empty()) 
                {
                    cout << "Train list is empty!\n";
                    break;
                }
                
                cout << "\n--- Deleting train ---\n";
                cout << "Enter train number to delete: ";
                int num;
                cin >> num;
                cin.ignore();
                
                auto it = remove_if(trains.begin(), trains.end(),
                    [num](const TRAIN& t) { return t.getTrainNumber() == num; });
                
                if (it != trains.end()) 
                {
                    trains.erase(it, trains.end());
                    cout << "Train deleted!\n";
                } else 
                {
                    cout << "Train with number " << num << " not found.\n";
                }
                break;
            }
            
            case 4: 
            {
                if (trains.empty()) 
                {
                    cout << "Train list is empty!\n";
                    break;
                }
                
                cout << "\n--- All trains ---\n";
                cout << left << setw(20) << "Destination" 
                     << setw(10) << "Number" 
                     << setw(10) << "Time" << endl;
                cout << string(40, '-') << endl;
                
                for (const auto& train : trains) 
                {
                    cout << train << endl;
                }
                break;
            }
            
            case 5: 
            {
                cout << "\n--- Find train by number ---\n";
                cout << "Enter train number: ";
                int num;
                cin >> num;
                cin.ignore();
                
                bool found = false;
                for (const auto& train : trains) 
                {
                    if (train.getTrainNumber() == num) 
                    {
                        cout << "\nFound train:\n";
                        cout << left << setw(20) << "Destination" 
                             << setw(10) << "Number" 
                             << setw(10) << "Time" << endl;
                        cout << string(40, '-') << endl;
                        cout << train << endl;
                        found = true;
                        break;
                    }
                }
                
                if (!found) 
                {
                    cout << "Train with number " << num << " not found.\n";
                }
                break;
            }
            
            case 6: 
            {
                TRAIN newTrain;
                cout << "\n--- Add train at position ---\n";
                cout << "Enter position (starting from 1): ";
                int position;
                cin >> position;
                
                if (position < 1 || position > trains.size() + 1) {
                    cout << "Invalid position!\n";
                    break;
                }
                
                cout << "Enter train data:\n";
                cin >> newTrain;
                
                trains.insert(trains.begin() + (position - 1), newTrain);
                sort(trains.begin(), trains.end());
                cout << "Train added at position " << position << "!\n";
                break;
            }
            
            case 7: 
            {
                cout << "Exiting program.\n";
                break;
            }
            
            default: 
            {
                cout << "Invalid choice. Try again.\n";
                break;
            }
        }
    } while (choice != 7);

    return 0;
}