#include <stdio.h>

struct Process {
    int pid;        // Process ID
    int arrival;    // Arrival time
    int burst;      // Burst time
    int completion; // Completion time
    int turnaround; // Turnaround time
    int waiting;    // Waiting time
};

// Function to perform FCFS scheduling for a queue
void fcfs(struct Process p[], int n) {
    int time = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival)
            time = p[i].arrival;
        time += p[i].burst;
        p[i].completion = time;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }
}

void display(struct Process p[], int n, char type[]) {
    printf("\n--- %s Processes (FCFS) ---\n", type);
    printf("PID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t\t%d\t\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst,
               p[i].completion, p[i].turnaround, p[i].waiting);
    }
}

int main() {
    int n1, n2;
    struct Process sys[10], user[10];

    printf("Enter number of System Processes: ");
    scanf("%d", &n1);
    for (int i = 0; i < n1; i++) {
        printf("\nSystem Process %d:\n", i + 1);
        sys[i].pid = i + 1;
        printf("Arrival Time: ");
        scanf("%d", &sys[i].arrival);
        printf("Burst Time: ");
        scanf("%d", &sys[i].burst);
    }

    printf("\nEnter number of User Processes: ");
    scanf("%d", &n2);
    for (int i = 0; i < n2; i++) {
        printf("\nUser Process %d:\n", i + 1);
        user[i].pid = i + 1;
        printf("Arrival Time: ");
        scanf("%d", &user[i].arrival);
        printf("Burst Time: ");
        scanf("%d", &user[i].burst);
    }

    // Schedule System processes first
    fcfs(sys, n1);

    // Next, schedule User processes (after system ones are done)
    int lastCompletion = (n1 > 0) ? sys[n1 - 1].completion : 0;
    int time = lastCompletion;
    for (int i = 0; i < n2; i++) {
        if (time < user[i].arrival)
            time = user[i].arrival;
        time += user[i].burst;
        user[i].completion = time;
        user[i].turnaround = user[i].completion - user[i].arrival;
        user[i].waiting = user[i].turnaround - user[i].burst;
    }

    // Display results
    display(sys, n1, "System");
    display(user, n2, "User");

    // Average calculations
    float avgTAT = 0, avgWT = 0;
    for (int i = 0; i < n1; i++) {
        avgTAT += sys[i].turnaround;
        avgWT += sys[i].waiting;
    }
    for (int i = 0; i < n2; i++) {
        avgTAT += user[i].turnaround;
        avgWT += user[i].waiting;
    }

    int total = n1 + n2;
    printf("\nAverage Turnaround Time: %.2f", avgTAT / total);
    printf("\nAverage Waiting Time: %.2f\n", avgWT / total);

    return 0;
}
