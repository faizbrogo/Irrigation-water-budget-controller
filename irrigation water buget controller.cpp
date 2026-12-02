#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <vector>

using namespace std;

class WaterBudgetException : public runtime_error {
public:
    explicit WaterBudgetException(const string& message)
        : runtime_error(message) {}
};

class Reservoir {
private:
    static double waterLevel;
    static double protectedLevel;

public:
    static void initialize(double initialWater, double minProtected) {
        if (initialWater < 0 || minProtected < 0) {
            throw invalid_argument("Water levels cannot be negative.");
        }
        waterLevel = initialWater;
        protectedLevel = minProtected;
    }

    static void allocateWater(double amount) {
        if (waterLevel - amount < protectedLevel) {
            throw WaterBudgetException(
                "DENIED - Request (" + to_string(static_cast<int>(amount)) +
                " L) would breach protected level (" +
                to_string(static_cast<int>(protectedLevel)) + " L)."
            );
        }
        waterLevel -= amount;
    }

    static void reportStatus() {
        double usable = waterLevel - protectedLevel;
        if (usable < 0) usable = 0;

        cout << "      [Reservoir Trace] Remaining: " << fixed << setprecision(1)
             << waterLevel << " L | Usable Above Protected: " << usable << " L\n";
    }

    static double getWaterLevel() { return waterLevel; }
    static double getProtectedLevel() { return protectedLevel; }
};

double Reservoir::waterLevel = 0.0;
double Reservoir::protectedLevel = 0.0;

class Plot {
private:
    const int plotId;
    string cropName;
    const double dailyWaterReq;
    int priority;

public:
    Plot(int id, const string& crop, double waterReq, int prio)
        : plotId(id), cropName(crop), dailyWaterReq(waterReq), priority(prio) {}

    int getPlotId() const { return plotId; }
    string getCropName() const { return cropName; }
    double getDailyWaterReq() const { return dailyWaterReq; }
    int getPriority() const { return priority; }
};

class IrrigationScheduler {
private:
    Plot* plots;
    int plotCount;
    static const int SCHEDULE_DAYS = 7;

    vector<int> getPriorityOrder() const {
        vector<int> order(plotCount);
        for (int i = 0; i < plotCount; ++i) {
            order[i] = i;
        }

        for (int i = 0; i < plotCount - 1; ++i) {
            for (int j = 0; j < plotCount - i - 1; ++j) {
                if (plots[order[j]].getPriority() > plots[order[j + 1]].getPriority()) {
                    int temp = order[j];
                    order[j] = order[j + 1];
                    order[j + 1] = temp;
                }
            }
        }
        return order;
    }

public:
    IrrigationScheduler(Plot plotArray[], int count)
        : plots(plotArray), plotCount(count) {}

    void runSchedule() const {
        vector<int> order = getPriorityOrder();

        cout << "==============================================================\n";
        cout << "           IRRIGATION WATER BUDGET CONTROLLER (7-DAY)         \n";
        cout << "==============================================================\n";
        cout << "Initial Reservoir Level : " << Reservoir::getWaterLevel() << " L\n";
        cout << "Protected Reserve Level : " << Reservoir::getProtectedLevel() << " L\n";
        cout << "==============================================================\n";

        int totalApproved = 0;
        int totalDenied = 0;

        for (int day = 1; day <= SCHEDULE_DAYS; ++day) {
            cout << "\n--- DAY " << day << " ---\n";

            for (int i = 0; i < plotCount; ++i) {
                const Plot& currentPlot = plots[order[i]];

                cout << "  Plot #" << currentPlot.getPlotId()
                     << " (" << left << setw(8) << currentPlot.getCropName() << ")"
                     << " | Priority: " << currentPlot.getPriority()
                     << " | Req: " << right << setw(5) << currentPlot.getDailyWaterReq() << " L -> ";

                try {
                    Reservoir::allocateWater(currentPlot.getDailyWaterReq());
                    cout << "ALLOCATED\n";
                    totalApproved++;
                } catch (const WaterBudgetException& ex) {
                    cout << ex.what() << "\n";
                    totalDenied++;
                }

                Reservoir::reportStatus();
            }
        }

        cout << "\n==============================================================\n";
        cout << "7-DAY SUMMARY: " << totalApproved << " allocations approved, "
             << totalDenied << " denied.\n";
        cout << "Final Reservoir Level: " << Reservoir::getWaterLevel() << " L\n";
        cout << "==============================================================\n";
    }
};

int main() {
    try {
        Reservoir::initialize(4800.0, 1000.0);

        const int NUM_PLOTS = 4;
        Plot farmPlots[NUM_PLOTS] = {
            Plot(1, "Corn",    200.0, 3),
            Plot(2, "Rice",    300.0, 1),
            Plot(3, "Orchard", 100.0, 4),
            Plot(4, "Wheat",   250.0, 2)
        };

        IrrigationScheduler scheduler(farmPlots, NUM_PLOTS);
        scheduler.runSchedule();

    } catch (const exception& e) {
        cerr << "Fatal Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}