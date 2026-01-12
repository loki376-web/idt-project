#include <iostream>
#include <string>
#include <map>
#include <iomanip>
#include <limits>

using namespace std;


void printStage(const string &title, int level) {
    string indent(2 + level * 4, ' ');
    cout << "\n" << indent << "[ " << title << " ]\n";

    if (level > 0) {
        string arrowIndent(2 + (level * 4) - 2, ' ');
        cout << arrowIndent << "|\n";
        cout << arrowIndent << "v\n";
    }
}


class Waste {
public:
    string type;
    double quantity;

    Waste(string t, double q) {
        type = t;
        quantity = q;
    }
};


class Processor {
private:
    map<string, double> cumulativeStore;
    map<string, double> latestStore;
    double totalWasteProcessed;
    double lastWasteProcessed;

   
    const double CO2_CONVERSION_FACTOR = 1.92;
      

public:
    Processor() {
        totalWasteProcessed = 0.0;
        lastWasteProcessed = 0.0;
    }

   
    void runDiagnostics() {
        cout << "\n>>> [ SYSTEM LOG: INITIALIZING MOLECULAR CONTROL UNIT ]" << endl;
        cout << "    > Scanning Vacuum Integrity... [OK]" << endl;
        cout << "    > Checking Thermal Sensors... [READY - 550C]" << endl;
        cout << "    > Emission Scrubber Status... [ACTIVE]" << endl;
    }

    void inputWaste(Waste &w) {
        runDiagnostics(); 
        latestStore.clear();
        lastWasteProcessed = 0.0;

        printStage("STAGE 1 : WASTE INPUT & DATA ACQUISITION", 0);
        cout << "  Input Profile : " << w.type << " molecular structure" << endl;
        cout << "  Initial Mass  : " << w.quantity << " kg" << endl;

        segregateWaste(w);
    }

    void segregateWaste(Waste &w) {
        printStage("STAGE 2 : AUTOMATED SEGREGATION UNIT", 1);

        if (w.type == "Organic")
            cout << "      Sensor Analysis: Organic / Biodegradable detected.\n";
        else if (w.type == "Plastic")
            cout << "      Sensor Analysis: High-Density Polymer detected.\n";
        else if (w.type == "Medical")
            cout << "      Sensor Analysis: Bio-Hazardous material detected.\n";
        else
            cout << "      Sensor Analysis: Mixed / Miscellaneous detected.\n";

        preprocessWaste(w);
    }

    void preprocessWaste(Waste &w) {
        printStage("STAGE 3 : PRE-PROCESSING & DECONTAMINATION", 2);

        if (w.type == "Organic") {
            cout << "          Centrifuging food waste: Reducing moisture...\n";
            cout << "          Grinding: Preparing for thermal breakdown...\n";
        }
        else if (w.type == "Plastic") {
            cout << "          Sorting: Separating PET from LDPE...\n";
            cout << "          Shredding: Increasing surface area for pyrolysis...\n";
        }
        else if (w.type == "Medical") {
            cout << "          Sealing: Locking containment chamber...\n";
            cout << "          Sterilization: Activating High-Intensity UV-C...\n";
        }
        else {
            cout << "          Scanning: Filtering non-combustible elements...\n";
            cout << "          Removing unsafe particulates...\n";
        }

        molecularProcessing(w);
    }

    void molecularProcessing(Waste &w) {
        printStage("STAGE 4 : MOLECULAR THERMAL PROCESSING", 3);

       
        if (w.type == "Organic") {
            cout << "              Action: Aerobic Decomposition at 60C...\n";
            cout << "              Breaking down Cellulose chains...\n";
            cumulativeStore["Organic Compost"] += w.quantity * 0.45;
            latestStore["Organic Compost"] += w.quantity * 0.45;
        }
        else if (w.type == "Plastic") {
            cout << "              Action: Low-Temp Pyrolysis (De-polymerization)...\n";
            cout << "              Recovering Carbon hydrocarbons...\n";
            cumulativeStore["Synthetic Fuel Oil"] += w.quantity * 0.15;
            latestStore["Synthetic Fuel Oil"] += w.quantity * 0.15;
        }
        else if (w.type == "Medical") {
            cout << "              Action: Plasma Gasification / Neutralization...\n";
            cout << "              Stabilizing biological molecules...\n";
            cumulativeStore["Decontaminated Ash"] += w.quantity * 0.2;
            latestStore["Decontaminated Ash"] += w.quantity * 0.2;
        }
        else {
            cout << "              Action: General Heat Stabilization...\n";
            cout << "              Converting to inert residue...\n";
            cumulativeStore["Inert Residue"] += w.quantity * 0.25;
            latestStore["Inert Residue"] += w.quantity * 0.25;
        }

        totalWasteProcessed += w.quantity;
        lastWasteProcessed = w.quantity;

        filtrationUnit();
    }

    void filtrationUnit() {
        printStage("STAGE 5 : EMISSION CONTROL & HEPA FILTRATION", 4);
        cout << "                  Scrubbing Carbon particulates...\n";
        cout << "                  Odor Neutralization: 100% Complete.\n";
    }

    void showCumulative() {
        showReport(cumulativeStore, totalWasteProcessed, "LIFETIME ENVIRONMENTAL IMPACT");
    }

    void showLatest() {
        showReport(latestStore, lastWasteProcessed, "LATEST CYCLE ANALYTICS");
    }

    void showReport(map<string,double> &store, double waste, string mode) {
        cout << "\n===============================================\n";
        cout << " " << mode << "\n";
        cout << "===============================================\n";

        if (store.empty()) {
            cout << "SYSTEM STATUS: Waiting for first processing cycle...\n";
            return;
        }

        for (auto &item : store) {
            cout << setw(22) << left << item.first
                 << " : " << fixed << setprecision(2)
                 << item.second << " kg\n";
        }

        cout << "-----------------------------------------------\n";
        cout << "Total Mass Diverted  : " << waste << " kg\n";
        
        cout << "Carbon Offset (CO2e) : " << waste * CO2_CONVERSION_FACTOR << " kg\n";
       
       
        cout << "===============================================\n";
    }

    void systemStatus() {
        cout << "\n[ SMART CONTROL PANEL - SYSTEM DIAGNOSTICS ]\n";
        cout << "Processor State : ACTIVE / OPTIMAL\n";
        cout << "Core Temperature : 542 C\n";
        cout << "Emission Profile : NEUTRAL\n";

        if (lastWasteProcessed <= 1.0) {
            cout << "Air Quality Index: EXCELLENT (No odor detected)\n";
        }
        else if (lastWasteProcessed <= 3.0) {
            cout << "Air Quality Index: NOMINAL (Active filtration)\n";
        }
        else {
            cout << "Air Quality Index: MONITORING (High capacity load)\n";
        }
    }

};

int main() {
    Processor processor;
    int choice;
    bool isWasteEntered = false;

    do {
        cout << "\n--- MOLECULAR WASTE PROCESSOR CONTROL INTERFACE ---";
        cout << "\n1. Initiate New Processing Cycle";
        cout << "\n2. View Impact Report (Cumulative)";
        cout << "\n3. View Impact Report (Latest)";
        cout << "\n4. Real-time System Status";
        cout << "\n5. System Shutdown / Exit\n";
        cout << "\nEnter Command Selection: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid Input. Please enter a choice between 1-5.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                int t;
                double q;
                string type;

                while (true) {
                    cout << "\nSelect Category [1:Organic, 2:Plastic, 3:Medical, 4:Other]: ";
                    if (!(cin >> t)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Input Error. Enter 1, 2, 3, or 4.\n";
                        continue;
                    }
                    if (t == 1) { type = "Organic"; break; }
                    else if (t == 2) { type = "Plastic"; break; }
                    else if (t == 3) { type = "Medical"; break; }
                    else if (t == 4) { type = "Other"; break; }
                    else cout << "Selection out of range.\n";
                }

                while (true) {
                    cout << "Enter mass for processing (kg): ";
                    if (!(cin >> q) || q < 0.1) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid mass. Minimum cycle required is 0.1 kg.\n";
                        continue;
                    }
                    break;
                }

                Waste w(type, q);
                processor.inputWaste(w);
                isWasteEntered = true;
                break;
            }
            case 2:
                if (!isWasteEntered) cout << "\nSystem Log: Access Denied. No cycle data recorded.\n";
                else processor.showCumulative();
                break;
            case 3:
                if (!isWasteEntered) cout << "\nSystem Log: Access Denied. No cycle data recorded.\n";
                else processor.showLatest();
                break;
            case 4:
                processor.systemStatus();
                break;
            case 5:
                cout << "Safe shutdown initiated. Cooling thermal chamber...\n";
                break;
            default:
                cout << "\nCommand not recognized.\n";
        }
    } while (choice != 5);
    return 0;
}