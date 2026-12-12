#include "history.h"
#include <iostream>
using namespace std;

void displayHistory(const History history[], int count) {
    if (count == 0) {
        cout << "No history available.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". "
             << history[i].expression
             << " = " << history[i].result << endl;
    }
}
