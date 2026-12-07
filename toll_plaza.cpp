// Toll Plaza Collection & Revenue Reporter (simple version)
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

const int MAX = 100, LANES = 3, TYPES = 4;
const char* typeName[TYPES] = {"Bike", "Car", "Bus", "Truck"};
const double rate[TYPES] = {20, 50, 150, 200};
const char* slotName[3] = {"Morning", "Afternoon", "Night"};

struct Transaction {
    char vehicleNo[15];
    int type;        // 0=Bike 1=Car 2=Bus 3=Truck
    int lane;        // 1 to 3
    int slot;        // 1=Morning 2=Afternoon 3=Night
    double amount;   // amount paid
};

class TollLane {
    int count[TYPES];
    double total[TYPES];
public:
    TollLane() { for (int i = 0; i < TYPES; i++) { count[i] = 0; total[i] = 0; } }
    void add(int type, double amt) { count[type]++; total[type] += amt; }
    int getCount(int t) const { return count[t]; }
    double getTotal(int t) const { return total[t]; }
    int allCount() const { int s = 0; for (int i = 0; i < TYPES; i++) s += count[i]; return s; }
    double allTotal() const { double s = 0; for (int i = 0; i < TYPES; i++) s += total[i]; return s; }
};

class TollPlaza {
    Transaction t[MAX];
    int n;
    TollLane lane[LANES];
    static int vehicleCount;          // vehicles passed through plaza
public:
    TollPlaza() { n = 0; }
    static int getVehicleCount() { return vehicleCount; }
    // toll by vehicle type, 20% discount for return journey
    static double toll(int type, bool returnTrip) {
        return returnTrip ? rate[type] * 0.8 : rate[type];
    }
    void record(const char* no, int type, int ln, int slot, bool returnTrip) {
        if (n >= MAX || type < 0 || type >= TYPES || ln < 1 || ln > LANES ||
            slot < 1 || slot > 3) {
            cout << "Invalid data or storage full!\n";
            return;
        }
        strcpy(t[n].vehicleNo, no);
        t[n].type = type; t[n].lane = ln; t[n].slot = slot;
        t[n].amount = toll(type, returnTrip);
        lane[ln - 1].add(type, t[n].amount);
        cout << "Toll collected: Rs " << t[n].amount << "\n";
        n++;
        vehicleCount++;
    }
    // 1) report for all lanes
    void report(ostream& os = cout) const {
        os << "\n--- ALL LANES REPORT ---\n";
        os << left << setw(8) << "Lane" << setw(10) << "Vehicles" << "Revenue\n";
        double grand = 0;
        for (int i = 0; i < LANES; i++) {
            os << left << setw(8) << i + 1 << setw(10) << lane[i].allCount()
               << lane[i].allTotal() << "\n";
            grand += lane[i].allTotal();
        }
        os << "Total revenue: Rs " << grand << "\n";
        os << "\nVehicle-type-wise totals:\n";
        for (int k = 0; k < TYPES; k++) {
            int c = 0; double r = 0;
            for (int i = 0; i < LANES; i++) { c += lane[i].getCount(k); r += lane[i].getTotal(k); }
            os << left << setw(8) << typeName[k] << setw(10) << c << r << "\n";
        }
    }
    // 2) report for one lane
    void report(int ln, ostream& os = cout) const {
        if (ln < 1 || ln > LANES) { os << "Invalid lane!\n"; return; }
        os << "\n--- LANE " << ln << " REPORT ---\n";
        for (int k = 0; k < TYPES; k++)
            os << left << setw(8) << typeName[k] << setw(10)
               << lane[ln - 1].getCount(k) << lane[ln - 1].getTotal(k) << "\n";
        os << "Lane total: Rs " << lane[ln - 1].allTotal() << "\n";
    }
    // 3) report for one lane and one vehicle type
    void report(int ln, int type, ostream& os = cout) const {
        if (ln < 1 || ln > LANES || type < 0 || type >= TYPES) {
            os << "Invalid lane or type!\n"; return;
        }
        os << "\n--- LANE " << ln << " : " << typeName[type] << " ---\n";
        os << "Vehicles: " << lane[ln - 1].getCount(type)
           << "  Revenue: Rs " << lane[ln - 1].getTotal(type) << "\n";
        for (int i = 0; i < n; i++)
            if (t[i].lane == ln && t[i].type == type)
                os << t[i].vehicleNo << "  " << slotName[t[i].slot - 1]
                   << "  Rs " << t[i].amount << "\n";
    }
    // write everything to file at end of shift
    void saveShift(const char* file) const {
        ofstream f(file);
        f << fixed << setprecision(2);
        f << "SHIFT REPORT\nVehicles passed: " << vehicleCount << "\n\n";
        f << left << setw(14) << "Vehicle No" << setw(8) << "Type" << setw(6) << "Lane"
          << setw(12) << "Slot" << "Paid\n";
        for (int i = 0; i < n; i++)
            f << left << setw(14) << t[i].vehicleNo << setw(8) << typeName[t[i].type]
              << setw(6) << t[i].lane << setw(12) << slotName[t[i].slot - 1]
              << t[i].amount << "\n";
        report(f);
        for (int i = 1; i <= LANES; i++) report(i, f);
        f.close();
    }
};
int TollPlaza::vehicleCount = 0;

int main() {
    TollPlaza p;
    int ch;
    cout << fixed << setprecision(2);
    do {
        cout << "\n1.Add vehicle  2.All lanes report  3.Lane report\n"
             << "4.Lane+type report  5.End shift & save\n"
             << "Vehicles so far: " << TollPlaza::getVehicleCount() << "\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            char no[15]; int type, ln, slot; char r;
            cout << "Vehicle no: "; cin >> no;
            cout << "Type (1.Bike 2.Car 3.Bus 4.Truck): "; cin >> type;
            cout << "Lane (1-3): "; cin >> ln;
            cout << "Slot (1.Morning 2.Afternoon 3.Night): "; cin >> slot;
            cout << "Return journey? (y/n): "; cin >> r;
            p.record(no, type - 1, ln, slot, r == 'y' || r == 'Y');
        } else if (ch == 2) p.report();
        else if (ch == 3) { int ln; cout << "Lane: "; cin >> ln; p.report(ln); }
        else if (ch == 4) {
            int ln, type;
            cout << "Lane: "; cin >> ln;
            cout << "Type (1.Bike 2.Car 3.Bus 4.Truck): "; cin >> type;
            p.report(ln, type - 1);
        } else if (ch == 5) {
            p.saveShift("shift_report.txt");
            cout << "Saved to shift_report.txt\n";
        }
    } while (ch != 5);
    cout << "Press Enter to exit...";
    cin.ignore(); cin.get();   // keeps console window open
    return 0;
}
