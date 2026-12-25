#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <thread>
#include <chrono>
using namespace std;

void ClearConsole() {
    system("cls || clear");
}

void EnterContinue() {
    cout << "==== Please Press The Enter Key To Continue ====" << endl;
    cin.get();
}

void PrintSimSettings(float Gravity, float Height, float Mass, float Speed, string ItemName, float IWidth, float ILength, float IHeight, float IMaterial, float IDiameter, float StepTime, float RefreshTime) {
    cout << "==== Simulation Settings ====" << endl;
    cout << "[1] Gravity: " << Gravity << " m/s²" << endl;
    cout << "[2] Height: " << Height << " m" << endl;
    cout << "[3] Mass: " << Mass << " kg" << endl;
    cout << "[4] Speed: " << Speed << " m/s" << endl;
    cout << "==== Simulation Item Details ====" << endl;
    cout << "[5] Item Name: " << ItemName << endl;
    cout << "[6] Item Width: " << IWidth << " m" << endl;
    cout << "[7] Item Length: " << ILength << " m" << endl;
    cout << "[8] Item Height: " << IHeight << " m" << endl;
    cout << "[9] Item Material: " << IMaterial << " kg/m³" << endl;
    cout << "[10] Item Diameter: " << IDiameter << " m" << endl;
    cout << "==== Playback Settings ====" << endl;
    cout << "[11] Step Time: " << StepTime << " s" << endl;
    cout << "[12] Refresh Time: " << RefreshTime << " s" << endl;
}

int main() {
    cout << "Hello, user!" << endl;
    cout << "Welcome to the FreeFall Physics Simulator!" << endl;
    cout << "By: SmallWhite" << endl;
    EnterContinue();

    float PI = 3.14159265;
    float Gravity = 9.81; // m/s^2
    float Height = 100;   // m
    float Mass = 0.0;     // kg
    float Speed = 0.0;    // m/s
    float StepTime = 0.25; // s
    float RefreshTime = 0.01; // s
    vector<string> ItemList = {"Box", "Sphere"};
    string ItemName = "";
    float IWidth = 0.0;    // m
    float ILength = 0.0;   // m
    float IHeight = 0.0;   // m
    float IMaterial = 0.0; // kg/m³
    float IDiameter = 0.0; // m
    string UserInput = "";
    string ErrorMsg = "";

    while (true) {
        ClearConsole();
        PrintSimSettings(Gravity, Height, Mass, Speed, ItemName, IWidth, ILength, IHeight, IMaterial, IDiameter, StepTime, RefreshTime);
        cout << "  " << endl;
        if (!ErrorMsg.empty()) {
            cout << "[ERROR] " << ErrorMsg << endl;
            ErrorMsg = "";
        }
        cout << "Please enter the numbers to select the ITEM for the simulation: \n" << endl;
        for (int i = 0; i < ItemList.size(); ++i) {
            cout << "[" << i + 1 << "] " << ItemList[i] << endl;
        }
        cin >> UserInput;
        if (UserInput == "1") {
            ItemName = "Box";
            IWidth = 0.5;
            ILength = 0.5;
            IHeight = 0.5;
            IDiameter = 0.0;
            IMaterial = 7874; // Iron
            Mass = IWidth * ILength * IHeight * IMaterial;
            break;
        } else if (UserInput == "2") {
            ItemName = "Sphere";
            IWidth = 0.0;
            ILength = 0.0;
            IHeight = 0.0;
            IDiameter = 0.5;
            IMaterial = 7874; // Iron
            float r = IDiameter / 2.0;
            Mass = (4.0 / 3.0) * PI * r * r * r * IMaterial;
            break;
        } else {
            ErrorMsg = "Invalid item. Please enter 1 or 2.";
        }
    }

    while (true) {
        ClearConsole();
        PrintSimSettings(Gravity, Height, Mass, Speed, ItemName, IWidth, ILength, IHeight, IMaterial, IDiameter, StepTime, RefreshTime);
        if (!ErrorMsg.empty()) {
            cout << "[ERROR] " << ErrorMsg << endl;
            ErrorMsg = "";
        }
        cout << "Please enter the numbers to change the settings (Enter exit to CONFIRM): ";
        cin >> UserInput;
        if (UserInput == "exit") {
            break;
        }
        if (UserInput == "1") {
            cout << "Enter new Gravity (m/s²): ";
            cin >> Gravity;
        } else if (UserInput == "2") {
            cout << "Enter new Height (m): ";
            cin >> Height;
        } else if (UserInput == "4") {
            cout << "Enter new Speed (m/s): ";
            cin >> Speed;
        } else if (UserInput == "6" && ItemName == "Box") {
            cout << "Enter new Item Width (m): ";
            cin >> IWidth;
            Mass = IWidth * ILength * IHeight * IMaterial;
        } else if (UserInput == "7" && ItemName == "Box") {
            cout << "Enter new Item Length (m): ";
            cin >> ILength;
            Mass = IWidth * ILength * IHeight * IMaterial;
        } else if (UserInput == "8" && ItemName == "Box") {
            cout << "Enter new Item Height (m): ";
            cin >> IHeight;
            Mass = IWidth * ILength * IHeight * IMaterial;
        } else if (UserInput == "9") {
            cout << "Enter new Item Material (kg/m³): ";
            cin >> IMaterial;
            if (ItemName == "Box") {
                Mass = IWidth * ILength * IHeight * IMaterial;
            } else if (ItemName == "Sphere") {
                float r = IDiameter / 2.0;
                Mass = (4.0 / 3.0) * PI * r * r * r * IMaterial;
            }
        } else if (UserInput == "10" && ItemName == "Sphere") {
            cout << "Enter new Item Diameter (m): ";
            cin >> IDiameter;
            float r = IDiameter / 2.0;
            Mass = (4.0 / 3.0) * PI * r * r * r * IMaterial;
        } else if (UserInput == "11") {
            cout << "Enter new Step Time (s): ";
            float NewStepTime;
            cin >> NewStepTime;
            if (NewStepTime > 0.0) {
                StepTime = NewStepTime;
            } else {
                ErrorMsg = "Step Time must be greater than 0.";
            }
        } else if (UserInput == "12") {
            cout << "Enter new Refresh Time (s): ";
            float NewRefreshTime;
            cin >> NewRefreshTime;
            if (NewRefreshTime > 0.0) {
                RefreshTime = NewRefreshTime;
            } else {
                ErrorMsg = "Refresh Time must be greater than 0.";
            }
        } else {
            ErrorMsg = "Invalid input or field not applicable to " + ItemName + ".";
        }
    }

    float AirDensity = 1.225; //kg/m³
    float Area = 0.0;
    float DragCoeff = 0.0;

    if (ItemName == "Box") {
        Area = IWidth * ILength;
        DragCoeff = 1.05;
    } else if (ItemName == "Sphere") {
        float r = IDiameter / 2.0;
        Area = PI * r * r;
        DragCoeff = 0.47;
    }

    float t = 0.0;
    float InitialHeight = Height;
    int TrackRows = 20;

    cout << fixed << setprecision(2);

    while (Height > 0.0) {
        float DragForce = 0.5 * AirDensity * Speed * Speed * DragCoeff * Area;
        float NetAccel = Gravity - (DragForce / Mass);

        Speed += NetAccel * StepTime;
        Height -= Speed * StepTime;
        t += StepTime;

        if (Height < 0.0) Height = 0.0;

        int CurrentRow = TrackRows;
        if (InitialHeight > 0.0) {
            CurrentRow = TrackRows - (int)((Height / InitialHeight) * TrackRows);
        }

        ClearConsole();
        cout << "==== Simulation (" << ItemName << " | Mass: " << Mass << " kg) ====" << endl;
        for (int row = 0; row <= TrackRows; ++row) {
            if (row == CurrentRow) {
                if (ItemName == "Box") {
                    cout << "    [■]   <-- " << Height << " m" << endl;
                } else {
                    cout << "    (●)   <-- " << Height << " m" << endl;
                }
            } else {
                cout << "     |    " << endl;
            }
        }
        cout << "========== Ground ==========" << endl;
        cout << "Time: " << t << "s | Height: " << Height << "m | Speed: " << Speed << "m/s\n";

        this_thread::sleep_for(chrono::milliseconds((int)(StepTime * (RefreshTime*1000))));
    }

    return 0;
}
