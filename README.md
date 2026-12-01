# Railway_Reservation_Syatem
[README.md](https://github.com/user-attachments/files/35692996/README.md)
# Railway Reservation System

A menu-driven **Railway Reservation System** written in C. The program
manages passenger bookings, ticket cancellations, confirmed seats, and a
waiting list using fundamental data structures.

## Features

-   **Book Ticket** -- Registers a passenger and assigns an available
    seat.
-   **Automatic Waiting List** -- Adds a passenger to the waiting list
    when all seats are occupied.
-   **Cancel Ticket** -- Cancels a confirmed or waiting-list ticket.
-   **Waiting-list Promotion** -- When a confirmed ticket is cancelled,
    the first eligible waiting passenger is promoted and receives the
    released seat.
-   **Display All Passengers** -- Shows all passenger records and their
    current status.
-   **Display Confirmed Passengers** -- Lists passengers with confirmed
    tickets.
-   **Display Waiting List** -- Lists passengers currently waiting for a
    seat.
-   **Display Available Seats** -- Shows seats that are currently
    available.
-   **Search Passenger** -- Finds a passenger using their passenger ID.

## Data Structures Used

  -----------------------------------------------------------------------
  Data structure                      Purpose
  ----------------------------------- -----------------------------------
  Singly Linked List                  Stores passenger records.

  Circular Queue                      Manages available seat numbers.

  Normal Queue                        Maintains waiting passengers in
                                      first-in, first-out (FIFO) order.
  -----------------------------------------------------------------------

## Program Limits and Status Codes

-   Maximum seats: **5**
-   Maximum waiting-list entries: **100**
-   Passenger IDs are generated automatically, starting from `1`.

Passenger status values:

  Code   Status
  ------ -----------
  `1`    Confirmed
  `2`    Waiting
  `0`    Cancelled

## Requirements

-   A C compiler such as GCC (MinGW on Windows).
-   A terminal or code editor such as Visual Studio Code.

## How to Compile and Run

### Windows (PowerShell / VS Code terminal)

Save the source code as `app.c`, then open the terminal in the folder
containing the file.

Compile:

``` powershell
gcc app.c -o railway_reservation
```

Run:

``` powershell
.\railway_reservation.exe
```

If your source file has a different name, replace `app.c` in the compile
command with that filename.

### Linux / macOS

``` bash
gcc app.c -o railway_reservation
./railway_reservation
```

## How to Use

After starting the program, a menu appears:

1.  Book Ticket
2.  Cancel Ticket
3.  Display All Passengers
4.  Display Confirmed Passengers
5.  Display Waiting List
6.  Display Available Seats
7.  Search Passenger
8.  Exit

Enter the number of the operation you want to perform and follow the
prompts. Each passenger receives a unique ID, which is used to search
for or cancel their ticket.

## Project Structure

``` text
Railway-Reservation-System/
├── app.c
└── README.md
```

## Important Notes

-   The program starts with five available seats.
-   Passenger records and queue information are stored in memory while
    the program is running.
-   **Data is not saved to a file or database.** All records are lost
    when the program exits.
-   This is a basic console-based educational project; it is not
    connected to a real railway booking service.

## Concepts Demonstrated

C structures, pointers, dynamic memory allocation (`malloc` and `free`),
singly linked lists, circular queues, FIFO queues, functions,
conditional statements, loops, and menu-driven programming.

## Author

Add your name and college details here if required.
