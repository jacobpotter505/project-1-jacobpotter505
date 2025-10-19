#include <iostream>
using namespace std;

struct _capacitor {
    double* time;
    double* voltage;
    double* current;
    double C;
};
typedef struct _capacitor Capacitor;

void cal_voltag_current(Capacitor* cap, double dt, double final_time, double R)
{
    int n = (int)(final_time / dt);
    double invC = 1.0 / cap->C;

    cap->time[0] = 0;
    cap->voltage[0] = 0;
    cap->current[0] = 1e-2;

    for (int i = 1; i <= n; i++) {
        cap->time[i] = i * dt;
        cap->current[i] = 1e-2;
        cap->voltage[i] = cap->voltage[i-1] + cap->current[i-1] * dt * invC;
    }

    cout << "case: constant current\n";
    for (int i = 0; i <= n; i += 200) {
        cout << "i=" << i << "  t=" << cap->time[i]
             << "  V=" << cap->voltage[i]
             << "  I=" << cap->current[i] << "\n";
    }

    cap->time[0] = 0;
    cap->voltage[0] = 0;
    cap->current[0] = 10.0 / R;

    for (int i = 1; i <= n; i++) {
        cap->time[i] = i * dt;
        cap->current[i] = cap->current[i-1] - (cap->current[i-1] / (R * cap->C)) * dt;
        cap->voltage[i] = cap->voltage[i-1] + cap->current[i-1] * dt * invC;
    }

    cout << "case: constant voltage (with R)\n";
    for (int i = 0; i <= n; i += 200) {
        cout << "i=" << i << "  t=" << cap->time[i]
             << "  V=" << cap->voltage[i]
             << "  I=" << cap->current[i] << "\n";
    }
}

int main()
{
    double dt = 1e-10;
    double final_time = 5e-6;
    int num_step = (int)(final_time / dt);
    double R = 1000.0;
    double Cval = 100e-12;

    Capacitor cap;
    cap.C = Cval;
    cap.time = new double[num_step + 1];
    cap.voltage = new double[num_step + 1];
    cap.current = new double[num_step + 1];

    cal_voltag_current(&cap, dt, final_time, R);

    delete[] cap.time;
    delete[] cap.voltage;
    delete[] cap.current;
    return 0;
}