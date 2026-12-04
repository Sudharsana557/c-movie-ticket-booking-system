# C Movie Ticket Booking System

A console-based Movie Ticket Booking System developed using C programming. This application allows users to view seat availability, select movies and show timings, and book tickets across different seating categories.

## Features

- Display available movies and show timings.
- Check vacant seats by seating category.
- Book 1 to 10 seats per transaction.
- Three seating categories: Economy, Premium, and VIP.
- Automatic ticket fare calculation.
- Save booking records in a text file (`movie_log.txt`).

## Technologies Used

- C Programming
- Standard C Libraries
- File Handling
- Structures and Arrays

## Seat Categories and Pricing

| Category | Seat Numbers | Price |
|---|---|---|
| Economy | 1–30 | $80 |
| Premium | 31–70 | $120 |
| VIP | 71–100 | $150 |

## Application Screenshots

### 1. Seat Availability

![Seat Availability Output](seat-availability-output.png)

### 2. Movie Ticket Booking

![Movie Ticket Booking Output](book-movie-output.png)

### 3. Booking Log

![Movie Booking Log](movie_log_txt_print.png)
## How to Run

1. Clone this repository.
2. Open the project folder in a terminal.
3. Compile the C program:

```bash
gcc "movie ticket system.c" -o movie_booking
```

4. Run the application:

```bash
./movie_booking
```

## Concepts Covered

- Functions
- Structures
- Arrays
- Conditional Statements
- Loops
- File Handling
- Boolean Operations

## Author

**Sudharsanam P**

GitHub: [Sudharsana557](https://github.com/Sudharsana557)
