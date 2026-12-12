
#ifndef HISTORY_H
#define HISTORY_H

#define HISTORY_SIZE 100

struct History {
    char expression[200];
    double result;
};

void addHistory(
    History history[],
    int& count,
    const char expression[],
    double result
);

void displayHistory(
    const History history[],
    int count
);

void searchHistory(
    const History history[],
    int count,
    const char expression[]
);

#endif
