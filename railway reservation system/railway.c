#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEATS 5
#define MAX_WAITING 100

/* Passenger Linked List */

struct Passenger
{
    int id;
    char name[50];
    int age;
    int seatNo;
    int status;
    struct Passenger *next;
};

struct Passenger *head = NULL;

/*
Status:
1 = Confirmed
2 = Waiting
0 = Cancelled
*/

/* Circular Queue for Available Seats */

int seatQueue[MAX_SEATS];
int front = -1;
int rear = -1;

/* Normal Queue for Waiting List */

int waitingQueue[MAX_WAITING];
int waitFront = 0;
int waitRear = -1;

int nextId = 1;


/* Function to find passenger */

struct Passenger* findPassenger(int id)
{
    struct Passenger *temp = head;

    while (temp != NULL)
    {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}


/* Insert passenger into linked list */

void insertPassenger(struct Passenger *newPassenger)
{
    newPassenger->next = head;
    head = newPassenger;
}


/* Circular Queue: Insert available seat */

void enqueueSeat(int seat)
{
    if ((rear + 1) % MAX_SEATS == front)
    {
        printf("\nSeat queue is full!\n");
        return;
    }

    if (front == -1)
    {
        front = 0;
        rear = 0;
    }
    else
    {
        rear = (rear + 1) % MAX_SEATS;
    }

    seatQueue[rear] = seat;
}


/* Circular Queue: Remove available seat */

int dequeueSeat()
{
    int seat;

    if (front == -1)
        return -1;

    seat = seatQueue[front];

    if (front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        front = (front + 1) % MAX_SEATS;
    }

    return seat;
}


/* Normal Queue: Insert waiting passenger */

void enqueueWaiting(int id)
{
    int i;

    if (waitRear == MAX_WAITING - 1)
    {
        if (waitFront == 0)
        {
            printf("\nWaiting list is full!\n");
            return;
        }

        for (i = waitFront; i <= waitRear; i++)
        {
            waitingQueue[i - waitFront] = waitingQueue[i];
        }

        waitRear = waitRear - waitFront;
        waitFront = 0;
    }

    waitingQueue[++waitRear] = id;
}


/* Normal Queue: Remove waiting passenger */

int dequeueWaiting()
{
    int id;

    while (waitFront <= waitRear)
    {
        id = waitingQueue[waitFront++];

        struct Passenger *p = findPassenger(id);

        /* Ignore cancelled passengers */

        if (p != NULL && p->status == 2)
        {
            if (waitFront > waitRear)
            {
                waitFront = 0;
                waitRear = -1;
            }

            return id;
        }
    }

    waitFront = 0;
    waitRear = -1;

    return -1;
}


/* Initialize available seats */

void initializeSeats()
{
    int i;

    for (i = 1; i <= MAX_SEATS; i++)
    {
        enqueueSeat(i);
    }
}


/* Book Ticket */

void bookTicket()
{
    struct Passenger *newPassenger;

    int seat;

    newPassenger = (struct Passenger*)
                   malloc(sizeof(struct Passenger));

    if (newPassenger == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    newPassenger->id = nextId++;

    printf("\nEnter Passenger Name: ");

    getchar();

    fgets(newPassenger->name,
          sizeof(newPassenger->name), stdin);

    newPassenger->name[
        strcspn(newPassenger->name, "\n")
    ] = '\0';

    printf("Enter Passenger Age: ");

    scanf("%d", &newPassenger->age);

    newPassenger->seatNo = -1;
    newPassenger->status = 2;

    seat = dequeueSeat();

    if (seat != -1)
    {
        newPassenger->seatNo = seat;
        newPassenger->status = 1;

        printf("\nTicket Confirmed Successfully!\n");
        printf("Seat Number: %d\n", seat);
    }
    else
    {
        enqueueWaiting(newPassenger->id);

        printf("\nAll seats are booked!\n");
        printf("Passenger added to Waiting List.\n");
    }

    insertPassenger(newPassenger);

    printf("Passenger ID: %d\n", newPassenger->id);
}


/* Cancel Ticket */

void cancelTicket()
{
    int id;
    int seat;
    int waitingId;

    struct Passenger *p;
    struct Passenger *waitingPassenger;

    printf("\nEnter Passenger ID to Cancel: ");
    scanf("%d", &id);

    p = findPassenger(id);

    if (p == NULL || p->status == 0)
    {
        printf("\nInvalid Passenger ID or Ticket Already Cancelled!\n");
        return;
    }

    /* Cancel waiting passenger */

    if (p->status == 2)
    {
        p->status = 0;

        printf("\nWaiting List Ticket Cancelled Successfully!\n");
        return;
    }

    /* Cancel confirmed passenger */

    seat = p->seatNo;

    p->status = 0;
    p->seatNo = -1;

    printf("\nTicket Cancelled Successfully!\n");

    /* Promote first waiting passenger */

    waitingId = dequeueWaiting();

    if (waitingId != -1)
    {
        waitingPassenger = findPassenger(waitingId);

        waitingPassenger->status = 1;
        waitingPassenger->seatNo = seat;

        printf("\nWaiting Passenger Promoted!\n");
        printf("Passenger Name: %s",
               waitingPassenger->name);
        printf("New Seat Number: %d\n", seat);
    }
    else
    {
        enqueueSeat(seat);

        printf("\nSeat %d is now Available.\n", seat);
    }
}


/* Display All Passengers */

void displayAllPassengers()
{
    struct Passenger *temp = head;

    if (temp == NULL)
    {
        printf("\nNo Passenger Records Found!\n");
        return;
    }

    printf("\n========== ALL PASSENGERS ==========\n");

    printf("%-8s %-20s %-8s %-10s %-12s\n",
           "ID", "Name", "Age", "Seat", "Status");

    while (temp != NULL)
    {
        printf("%-8d %-20s %-8d %-10d ",
               temp->id,
               temp->name,
               temp->age,
               temp->seatNo);

        if (temp->status == 1)
            printf("Confirmed\n");

        else if (temp->status == 2)
            printf("Waiting\n");

        else
            printf("Cancelled\n");

        temp = temp->next;
    }
}


/* Display Confirmed Passengers */

void displayConfirmed()
{
    struct Passenger *temp = head;
    int found = 0;

    printf("\n========== CONFIRMED PASSENGERS ==========\n");

    while (temp != NULL)
    {
        if (temp->status == 1)
        {
            printf("\nPassenger ID: %d", temp->id);
            printf("\nName: %s", temp->name);
            printf("\nAge: %d", temp->age);
            printf("\nSeat Number: %d\n", temp->seatNo);

            found = 1;
        }

        temp = temp->next;
    }

    if (!found)
        printf("\nNo Confirmed Passengers!\n");
}


/* Display Waiting List */

void displayWaiting()
{
    struct Passenger *temp = head;
    int found = 0;

    printf("\n========== WAITING LIST ==========\n");

    while (temp != NULL)
    {
        if (temp->status == 2)
        {
            printf("\nPassenger ID: %d", temp->id);
            printf("\nName: %s", temp->name);
            printf("\nAge: %d\n", temp->age);

            found = 1;
        }

        temp = temp->next;
    }

    if (!found)
        printf("\nWaiting List is Empty!\n");
}


/* Display Available Seats */

void displayAvailableSeats()
{
    int i;

    if (front == -1)
    {
        printf("\nNo Seats Available!\n");
        return;
    }

    printf("\nAvailable Seats: ");

    i = front;

    while (1)
    {
        printf("%d ", seatQueue[i]);

        if (i == rear)
            break;

        i = (i + 1) % MAX_SEATS;
    }

    printf("\n");
}


/* Search Passenger */

void searchPassenger()
{
    int id;

    struct Passenger *p;

    printf("\nEnter Passenger ID: ");
    scanf("%d", &id);

    p = findPassenger(id);

    if (p == NULL)
    {
        printf("\nPassenger Not Found!\n");
        return;
    }

    printf("\nPassenger Details\n");

    printf("ID: %d\n", p->id);
    printf("Name: %s", p->name);
    printf("Age: %d\n", p->age);

    if (p->status == 1)
    {
        printf("Status: Confirmed\n");
        printf("Seat Number: %d\n", p->seatNo);
    }
    else if (p->status == 2)
    {
        printf("Status: Waiting\n");
    }
    else
    {
        printf("Status: Cancelled\n");
    }
}


/* Free allocated memory */

void freeMemory()
{
    struct Passenger *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;

        free(temp);
    }
}


/* Main Function */

int main()
{
    int choice;

    initializeSeats();

    do
    {
        printf("\n");
        printf("========================================\n");
        printf("   RAILWAY RESERVATION SYSTEM\n");
        printf("========================================\n");

        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Display All Passengers\n");
        printf("4. Display Confirmed Passengers\n");
        printf("5. Display Waiting List\n");
        printf("6. Display Available Seats\n");
        printf("7. Search Passenger\n");
        printf("8. Exit\n");

        printf("========================================\n");

        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid Input!\n");

            while (getchar() != '\n');

            continue;
        }

        switch (choice)
        {
            case 1:
                bookTicket();
                break;

            case 2:
                cancelTicket();
                break;

            case 3:
                displayAllPassengers();
                break;

            case 4:
                displayConfirmed();
                break;

            case 5:
                displayWaiting();
                break;

            case 6:
                displayAvailableSeats();
                break;

            case 7:
                searchPassenger();
                break;

            case 8:
                freeMemory();

                printf("\nThank You for Using Railway Reservation System!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 8);

    return 0;
}
