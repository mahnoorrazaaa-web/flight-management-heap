#include<iostream>
#include<string>
#include<fstream>
using namespace std;

struct flight {
   int ID;
    string source;
    string destination;
    string airline;
    int departureHour;
    int departureMinute;
    int arrivalHour;
    int arrivalMinute;
    double duration;
    double price;
    string flightstatue;
    int delayMinutes;
    int priorityScore;
};
class flightSyestem {
public:
    flight heap[100];
    int heapSize;
    flightSyestem() {
        heapSize = 0;
    }
 int calculatePriority(flight& f){
    if (f.flightstatue == "Scheduled" || f.flightstatue=="scheduled"){
            f.delayMinutes = 0;
            f.priorityScore = 100;
        }
    else if (f.flightstatue == "Delayed"|| f.flightstatue =="delayed"){
            f.priorityScore = 200 + f.delayMinutes;
        }
   else if (f.flightstatue == "Emergency"|| f.flightstatue=="emergency"){

            f.priorityScore = 300 + f.delayMinutes;
        }
      return f.priorityScore;
    }
    bool higherPriority(flight a, flight b) {
      if (a.priorityScore != b.priorityScore) {
          return a.priorityScore > b.priorityScore;     //checks both conditions and return true or false
        }
        int timeA = a.departureHour * 60 + a.departureMinute;
        int timeB = b.departureHour * 60 + b.departureMinute;
        if (timeA != timeB) {
            return timeA < timeB;
        } 
      return a.ID < b.ID;
    }
    void heapifyUp(int i) {
        int parent = (i - 1) / 2;
        while (i > 0 && (higherPriority(heap[i], heap[parent]))){
            int parent = (i - 1) / 2;

            flight temp = heap[i];
              heap[i] = heap[parent];
             heap[parent] = temp;
                i = parent;
         
     
        }
    }
    void heapifyDown(int i) {           //restores the property of max heap when the root is replaced due to piorirty change
        while (true) { //find the children
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int highest = i;
            //check the left 
            if (left < heapSize && higherPriority(heap[left], heap[highest])) {
                highest = left;
            }// check right
            if (right < heapSize && higherPriority(heap[right], heap[highest])) {
                highest = right;
            }
            if (highest == i) {
                break;
            }//exchange
            flight temp = heap[i];
            heap[i] = heap[highest];
            heap[highest] = temp;
            i = highest;
        }
    }
    void heapInsert(flight f) {

        if (heapSize >= 100) {
            cout << "heap is full" << endl;
            return;
        }
        for (int i = 0; i < heapSize; i++) {
            if (heap[i].ID == f.ID) {
                cout << "ID already exists" << endl;
                return;
            }
        }
        if (f.flightstatue == "Scheduled" || f.flightstatue == "scheduled" ||
 f.flightstatue == "Delayed" || f.flightstatue == "delayed") {
            cout << "flight can be registered" << endl;
        }
        else {
            cout << "flight cannot be registered" << endl;
            return;
        }

        if (f.delayMinutes < 0 || f.delayMinutes > 99) {
            cout << "delay must be between 0 and 99 minutes" << endl;
            return;
        }
        if (f.flightstatue == "Scheduled" || f.flightstatue == "scheduled") {

            f.delayMinutes = 0;
        }
        calculatePriority(f);
        heap[heapSize] = f;
        heapifyUp(heapSize);
        heapSize++;

        cout << "flight added to departure queue" << endl;
    }
    void viewNextFlight() {
        if (heapSize == 0) {
            cout << "Departure queue is empty!" << endl;
            return;
        }
        cout << "ID: " << heap[0].ID << endl;
        cout << "source: " << heap[0].source << endl;
        cout << "destination: " << heap[0].destination << endl;
        cout <<"airline " << heap[0].airline << endl;
        cout << "departure: " << heap[0].departureHour << ":" << heap[0].departureMinute << endl;
        cout << "arrival: " << heap[0].arrivalHour << ":" << heap[0].arrivalMinute << endl;
        cout << "status: " << heap[0].flightstatue << endl;
        cout << "delay: " << heap[0].delayMinutes << " minutes" << endl;
        cout << "priority score: " << heap[0].priorityScore << endl;
    }
    void clearFlight(int ID) {
        int index = -1;
        int i = 0;

        while (i < heapSize && heap[i].ID != ID) {
            i++;
        }
    
        if (i < heapSize) {
            index = i;
        }
        if (index == -1) {
            cout << "flight not found in departure queue" << endl;
            return;
        }
        heap[index] = heap[heapSize - 1];
        heapSize--;
        if (index < heapSize) {
          if (index > 0 && higherPriority(heap[index], heap[(index - 1) / 2])) {
               heapifyUp(index);
            }
          else {
                heapifyDown(index);
          }
      }
        cout << "flight cleared from departure queue" << endl;
    }
    void declareEmergency(int ID) {
       for (int i = 0; i < heapSize; i++) {
         if (heap[i].ID == ID) {

    if (heap[i].flightstatue == "Emergency" || heap[i].flightstatue == "emergency") {

                 cout << "flight is already an Emergency" << endl;
                 return;
             }
                heap[i].flightstatue = "Emergency";
                calculatePriority(heap[i]);
                heapifyUp(i);

                cout << "flight declared as Emergency" << endl;
                return;
            }
        }

        cout << "Flight not found" << endl;
    }
    void updateDelay(int ID, int delay) {
        if (delay < 0 || delay > 99) {
            cout << "delay must be between 0 and 99 minutes" << endl;
            return;
        }

        for (int i = 0; i < heapSize; i++) {
            if (heap[i].ID == ID) {
                heap[i].delayMinutes = delay;

      if ((heap[i].flightstatue == "Scheduled" || heap[i].flightstatue == "scheduled") && delay > 0) {

                    heap[i].flightstatue = "Delayed";
                }
                calculatePriority(heap[i]);
        if (i > 0 && higherPriority(heap[i], heap[(i - 1) / 2])) {
                    heapifyUp(i);
             }
             else {
                    heapifyDown(i);
                }
         cout << "flight delay updated successfully" << endl;
                return;
            }
        }

        cout << "flight not found in departure queue" << endl;
    }
    void removeRoot() {
        if (heapSize == 0) {
            cout << "heap is empty" << endl;
            return;
        }
        heap[0] = heap[heapSize - 1];
        heapSize--;
        if (heapSize > 0) {
            heapifyDown(0); //replacing with root
        }
    }
    void displayBoard() {
        if (heapSize == 0) {
            cout << "departure queue is empty" << endl;
            return;
        }
        flightSyestem temp;     //temporary heap for displaying in sorted order piority wise

        temp.heapSize = heapSize;

        for (int i = 0; i < heapSize; i++) {
            temp.heap[i] = heap[i];
        }
        cout <<"departure board piorirty wise :" << endl;

        while (temp.heapSize > 0) {
            cout << "flight ID: " << temp.heap[0].ID << endl;
            cout << "source: " << temp.heap[0].source << endl;
            cout << "destination: " << temp.heap[0].destination << endl;
            cout << "airline: " << temp.heap[0].airline << endl;
            cout << "departure: " << temp.heap[0].departureHour << ":" << temp.heap[0].departureMinute << endl;
            cout << "arrival: " << temp.heap[0].arrivalHour << ":" << temp.heap[0].arrivalMinute << endl;
            cout << "status: " << temp.heap[0].flightstatue << endl;
            cout << "delay: " << temp.heap[0].delayMinutes << " minutes" << endl;
            cout << "priority score: " << temp.heap[0].priorityScore << endl;
            temp.removeRoot();
        }
    }
    void savePriorityFlights() {

        if (heapSize == 0) {
            cout << "no flights to save." << endl;
            
            return;
        }
        ofstream file("priority_flights.txt");

        if (!file) {
            cout << "File could not be opened" << endl;
            return;
        }
      
        for (int i = 0; i < heapSize; i++) {
            file << heap[i].ID << " " << heap[i].source << " " << 
                heap[i].destination << " " << heap[i].airline << " " <<
                heap[i].departureHour << " "
      << heap[i].departureMinute << " " << 
                heap[i].arrivalHour << " "
                << heap[i].arrivalMinute << " " <<
                heap[i].duration << " "<< heap[i].price << " "  <<
                heap[i].flightstatue << " "<< heap[i].delayMinutes << endl;
        }
        file.close();
        cout << "departure flights saved successfully" << endl;
    }
    void loadPriorityFlights() {
        ifstream file("priority_flights.txt");

        if (!file) {
            cout << "file could not be opened" << endl;
            return;
        }

        heapSize = 0;

        flight f;

        while (file >> f.ID >> f.source >> f.destination >> f.airline  >> f.departureHour  >> f.departureMinute  >> f.arrivalHour
            >> f.arrivalMinute  >> f.duration >> f.price >> f.flightstatue >> f.delayMinutes) {

            if (heapSize == 100) {
                cout << "heap is full" << endl;
                break;
            }
            if (f.flightstatue != "Scheduled" && f.flightstatue != "scheduled" &&
                f.flightstatue != "Delayed" && f.flightstatue != "delayed" &&
                f.flightstatue != "Emergency" && f.flightstatue != "emergency") {

                continue;
            }
            if (f.delayMinutes < 0 || f.delayMinutes > 99) {
                continue;
            }
            calculatePriority(f);

            heap[heapSize] = f;
            heapifyUp(heapSize);
            heapSize++;
        }
        file.close();
        cout << "Flights loaded successfully" << endl;
    }
};
int main() {
    flightSyestem s;
    int choice;

    do {
        cout << "Runway Command" << endl;
        cout << "1. Add Flight to Departure Queue" << endl;
        cout << "2. View Next Flight" << endl;
        cout << "3. Clear Flight" << endl;
        cout << "4. Declare Emergency" << endl;
        cout << "5. Update Delay" << endl;
        cout << "6. Display Departure Board" << endl;
        cout << "7. Save Flights" << endl;
        cout << "8. Load Flights" << endl;
        cout << "9. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            flight f;

            cout << "Enter Flight ID: ";
            cin >> f.ID;

            cout << "Enter Source: ";
            cin >> f.source;

            cout << "enter destination: ";
            cin >> f.destination;

            cout << "enter airline: ";
            cin >> f.airline;

            cout << "enter departure hour: ";
            cin >> f.departureHour;

            cout << "enter departure minute: ";
            cin >> f.departureMinute;
            
            cout << "enter arrival hour: ";
            cin >> f.arrivalHour;

            cout << "enter arrival minute: ";
            cin >> f.arrivalMinute;

            cout << "enter duration: ";
            cin >> f.duration;

            cout << "enter price: ";
            cin >> f.price;

            cout << "enter status (Scheduled or Delayed)" << endl;
            cin >> f.flightstatue;

            cout << "enter delay  (0-99): ";
            cin >> f.delayMinutes;

            s.heapInsert(f);
        }

        else if (choice == 2) {
            s.viewNextFlight();
        }

        else if (choice == 3) {
            int ID;

            cout << "enter flight ID to clear: ";
            cin >> ID;

            s.clearFlight(ID);
        }

        else if (choice == 4) {
            int ID;

            cout << "enter flight ID for emergency: ";
            cin >> ID;

            s.declareEmergency(ID);
        }

        else if (choice == 5) {
            int ID, delay;

            cout << "enter flight ID: ";
            cin >> ID;

            cout << "enter delay minutes: ";
            cin >> delay;

            s.updateDelay(ID, delay);
        }

        else if (choice == 6) {
            s.displayBoard();
        }

        else if (choice == 7) {
            s.savePriorityFlights();
        }

        else if (choice == 8) {
            s.loadPriorityFlights();
        }

        else if (choice == 9) {
            cout << "Exiting Phase 2" << endl;
        }

        else {
            cout << "Invalid choice" << endl;
        }

    } while (choice != 9);

    return 0;
}