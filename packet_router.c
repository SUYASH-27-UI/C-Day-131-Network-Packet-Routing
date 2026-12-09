
#include <stdio.h>

#define MAX 50

typedef struct {
    int id;
    int source;
    int destination;
    int priority;
} Packet;

Packet queue[MAX];
int count = 0;

void addPacket() {
    if (count == MAX) {
        printf("Router queue is full!\n");
        return;
    }

    Packet p;

    printf("Enter packet ID: ");
    scanf("%d", &p.id);

    printf("Enter source router: ");
    scanf("%d", &p.source);

    printf("Enter destination router: ");
    scanf("%d", &p.destination);

    printf("Enter priority (1=High, 2=Medium, 3=Low): ");
    scanf("%d", &p.priority);

    if (p.id <= 0 || p.source <= 0 ||
        p.destination <= 0 ||
        p.source == p.destination ||
        p.priority < 1 || p.priority > 3) {

        printf("Invalid packet details!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (queue[i].id == p.id) {
            printf("Packet ID already exists!\n");
            return;
        }
    }

    queue[count++] = p;

    printf("Packet added successfully!\n");
}

void processPacket() {
    if (count == 0) {
        printf("No packets available!\n");
        return;
    }

    int best = 0;

    for (int i = 1; i < count; i++) {
        if (queue[i].priority < queue[best].priority) {
            best = i;
        }
    }

    Packet p = queue[best];

    printf("\n===== PACKET ROUTED =====\n");
    printf("Packet ID: %d\n", p.id);
    printf("Source: Router %d\n", p.source);
    printf("Destination: Router %d\n", p.destination);

    for (int i = best; i < count - 1; i++) {
        queue[i] = queue[i + 1];
    }

    count--;
}

void viewPackets() {
    if (count == 0) {
        printf("Router queue is empty!\n");
        return;
    }

    printf("\n===== PENDING PACKETS =====\n");

    for (int i = 0; i < count; i++) {
        printf(
            "ID: %d | Source: %d | Destination: %d | Priority: %d\n",
            queue[i].id,
            queue[i].source,
            queue[i].destination,
            queue[i].priority
        );
    }
}

int main() {
    int choice;

    do {
        printf("\n===== NETWORK ROUTER =====\n");
        printf("1. Add Packet\n");
        printf("2. Process Packet\n");
        printf("3. View Packets\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                addPacket();
                break;

            case 2:
                processPacket();
                break;

            case 3:
                viewPackets();
                break;

            case 4:
                printf("Router shutting down...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
