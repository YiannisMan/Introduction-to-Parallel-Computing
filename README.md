# Introduction to Parallel Computing - Assignment (ENGLISH)

This repository contains the C code and detailed documentation for two assignments for the "Introduction to Parallel Computing" course at the [Department of Informatics and Computer Engineering](https://ice.uniwa.gr/en/home-page/) of the [University of West Attica](https://www.uniwa.gr/en/).

The project focuses on the implementation of parallel algorithms using **MPI (Message Passing Interface)**. The exercises explore two different communication models:
1.  **Point-to-Point Communication** (`MPI_Send` / `MPI_Recv`)
2.  **Collective Communication** (`MPI_Bcast`, `MPI_Scatter`, `MPI_Gather`)

## 📂 Repository Structure

The repository is organized into two main parts, each corresponding to one assignment.

### Part 1: Vector Processing with Point-to-Point Communication

This part focuses on parallel processing of a vector *X* (of length *n*) using only basic point-to-point communication functions (`MPI_Send` and `MPI_Recv`). The processor '0' acts as the main processor, distributing data and gathering results.

* 📄 `21390126_MANTZAKOS_EXERCISE_1.c`:
    * Reads the vector length *n* and its elements from the user.
    * Splits the vector into *p* sub-arrays (where *p* is the number of processors) and distributes them.
    * **Task (a):** Calculates the **mean value (μ)** of all vector elements.
    * **Task (b):** Finds the **maximum value (m)** among all vector elements.
    * **Task (c):** Calculates the **variance (var)** of the vector elements.
    * **Task (d):** Generates a new vector Δ, where each element is calculated as: $\delta i = |xi - m|^2$.
    * The program runs iteratively with a "Continue / Exit" menu.

---

### Part 2: Matrix Processing with Collective Communication

This part explores parallel processing of an *NxN* matrix *A* using MPI's collective communication functions. The workload is distributed evenly, assuming *N* is an integer multiple of the number of processors *p*.

* 📄 `21390126_MANTZAKOS_EXERCISE_2.c`:
    * Processor '0' reads the matrix *A* and its dimensions *N*.
    * **Task A:** Checks in parallel if the matrix *A* is **strictly diagonally dominant**.
    * **Task B:** If 'Yes', it proceeds to calculate in parallel the **maximum absolute value (m)** of the main diagonal elements ($m = max(|Aii|)$).
    * **Task C:** Constructs a new *NxN* matrix *B* in parallel, based on the following rules:
        * $B_{ii} = m$ (for diagonal elements)
        * $B_{ij} = m - |A_{ij}|$ (for non-diagonal elements)
    * **Task D:** Calculates in parallel the **minimum value** in matrix *B* and reports its coordinates (row, column).
    * All results are gathered and printed by processor '0'.

## 📝 Documentation

For a complete analysis of the implementations, code walkthroughs, and results of each exercise, please refer to the following documents (in Greek):

* **`21390126_MANTZAKOS_EXERCISE_1.pdf`**: Contains a detailed commentary and explanation of the solution for Exercise 1.
* **`21390126_MANTZAKOS_EXERCISE_2.pdf`**: Contains a detailed commentary and explanation of the solution for Exercise 2.

## 🚀 How to Run

To compile and run these programs, you need an MPI (Message Passing Interface) implementation installed (e.g., Open MPI, MPICH).

### Dependencies
* `mpi.h`
* `stdio.h`
* `stdlib.h`
* `math.h`

### Compilation

You must use the MPI C compiler wrapper, `mpicc`. The `-lm` flag is required for linking the math library.

```bash
# Compile Exercise 1
mpicc 21390126_MANTZAKOS_EXERCISE_1.c -o EXERCISE_1 -lm
# Compile Exercise 2
mpicc 21390126_MANTZAKOS_EXERCISE_2.c -o EXERCISE_2 -lm
```
The programs are executed using `mpiexec`, specifying the number of processors (`-np`).

```bash
# Run Exercise 1 with 4 processors
mpiexec -np 4 ./EXERCISE_1

# Run Exercise 2 with 4 processors
mpiexec -np 4 ./EXERCISE_2
```

# Εισαγωγή στον Παράλληλο Υπολογισμό - Εργασία (ΕΛΛΗΝΙΚΑ)

Αυτό το αποθετήριο περιέχει τον κώδικα C και την αναλυτική τεκμηρίωση για δύο εργασίες στο πλαίσιο του μαθήματος "Εισαγωγή στον Παράλληλο Υπολογισμό" του [Department of Informatics and Computer Engineering](https://ice.uniwa.gr/en/home-page/) of the [University of West Attica](https://www.uniwa.gr/en/).

Η εργασία επικεντρώνεται στην υλοποίηση παράλληλων αλγορίθμων με χρήση του MPI (Message Passing Interface). Οι ασκήσεις διερευνούν δύο διαφορετικά μοντέλα επικοινωνίας:
1.  **Επικοινωνία Σημείου-προς-Σημείο (Point-to-Point)** (`MPI_Send` / `MPI_Recv`)
2.  **Συλλογική Επικοινωνία (Collective)** (`MPI_Bcast`, `MPI_Scatter`, `MPI_Gather`)

## 📂 Δομή Αποθετηρίου

Το αποθετήριο είναι οργανωμένο σε δύο κύρια μέρη, καθένα από τα οποία αντιστοιχεί σε μία εργασία.

### Μέρος 1ο: Επεξεργασία Διανύσματος με Επικοινωνία Point-to-Point

Αυτό το μέρος εστιάζει στην παράλληλη επεξεργασία ενός διανύσματος *X* (of length *n*) χρησιμοποιώντας αποκλειστικά βασικές συναρτήσεις επικοινωνίας σημείου-προς-σημείο (`MPI_Send` and `MPI_Recv`). Ο επεξεργαστής '0' λειτουργεί ως κεντρικός, κατανέμοντας τα δεδομένα και συλλέγοντας τα αποτελέσματα.

* 📄 `21390126_MANTZAKOS_EXERCISE_1.c`:
    * Διαβάζει το μήκος n του διανύσματος και τα στοιχεία του από τον χρήστη.
    * Διαιρεί το διάνυσμα σε p υπο-διανύσματα (όπου p ο αριθμός των επεξεργαστών) και τα κατανέμει.
    * **Ερώτημα (α):** Υπολογίζει παράλληλα τη μέση τιμή (μ) των στοιχείων του διανύσματος.
    * **Ερώτημα (β):** Βρίσκει παράλληλα τη μέγιστη τιμή (m) των στοιχείων του διανύσματος.
    * **Ερώτημα (γ):** Υπολογίζει παράλληλα τη διασπορά (var) των στοιχείων του διανύσματος.
    * **Ερώτημα (δ):** Δημιουργεί ένα νέο διάνυσμα Δ, όπου κάθε στοιχείο υπολογίζεται ως: $\delta i = |xi - m|^2$.
    * Το πρόγραμμα εκτελείται επαναληπτικά μέσω ενός μενού επιλογών ("Συνέχεια / Έξοδος").

---

### Μέρος 2ο: Επεξεργασία Πίνακα με Συλλογική Επικοινωνία

Αυτό το μέρος διερευνά την παράλληλη επεξεργασία ενός πίνακα *A* διαστάσεων *NxN* χρησιμοποιώντας συναρτήσεις συλλογικής επικοινωνίας του MPI. Ο υπολογιστικός φόρτος ισοκατανέμεται, θεωρώντας ότι το *N* είναι ακέραιο πολλαπλάσιο του αριθμού των επεξεργαστών *p*.

* 📄 `21390126_MANTZAKOS_EXERCISE_2.c`:
    * Ο επεξεργαστής '0' διαβάζει τον πίνακα A και τις διαστάσεις του N.
    * **Ερώτημα Α:** Ελέγχει παράλληλα αν ο πίνακας *A* είναι **αυστηρά διαγώνια δεσπόζων**.
    * **Ερώτημα Β:** Αν 'Ναι', υπολογίζει παράλληλα το **μέγιστο κατ' απόλυτη τιμή στοιχείο (m)** της κυρίας διαγωνίου ($m = max(|Aii|)$).
    * **TΕρώτημα Γ:** Κατασκευάζει παράλληλα έναν νέο πίνακα *B* *NxN* , βάσει των κανόνων:
        * $B_{ii} = m$ (για στοιχεία διαγωνίου)
        * $B_{ij} = m - |A_{ij}|$ (για στοιχεία εκτός διαγωνίου)
    * **Ερώτημα Δ:** Υπολογίζει παράλληλα το **ελάχιστο στοιχείο** του πίνακα *B* και αναφέρει τις συντεταγμένες του (γραμμή, στήλη).
    * Όλα τα αποτελέσματα συλλέγονται και εκτυπώνονται από τον επεξεργαστή '0'.

## 📝 Τεκμηρίωση

Για μια πλήρη ανάλυση των υλοποιήσεων, επεξήγηση του κώδικα και των αποτελεσμάτων κάθε εργασίας, ανατρέξτε στα παρακάτω έγγραφα:

* **`21390126_MANTZAKOS_EXERCISE_1.pdf`**: Περιέχει αναλυτικό σχολιασμό και επεξήγηση της λύσης για την Άσκηση 1.
* **`21390126_MANTZAKOS_EXERCISE_2.pdf`**: Περιέχει αναλυτικό σχολιασμό και επεξήγηση της λύσης για την Άσκηση 2.

## 🚀 Εκτέλεση

Για τη μεταγλώττιση και εκτέλεση των προγραμμάτων, απαιτείται μια εγκατεστημένη υλοποίηση του MPI (Message Passing Interface) (π.χ. Open MPI, MPICH).

### Εξαρτήσεις
* `mpi.h`
* `stdio.h`
* `stdlib.h`
* `math.h`

### Μεταγλώττιση

Πρέπει να χρησιμοποιήσετε τον C compiler `mpicc` του MPI. Η παράμετρος `-lm` είναι απαραίτητη για τη σύνδεση με τη βιβλιοθήκη μαθηματικών.

```bash
# Μεταγλώττιση Άσκησης 1
mpicc 21390126_MANTZAKOS_EXERCISE_1.c -o EXERCISE_1 -lm

# Μεταγλώττιση Άσκησης 2
mpicc 21390126_MANTZAKOS_EXERCISE_2.c -o EXERCISE_2 -lm
```
Η εκτέλεση γίνεται μέσω της `mpiexec`, ορίζοντας τον αριθμό των επεξεργαστών (`-np`).

```bash
# Εκτέλεση Άσκησης 1 με 4 επεξεργαστές
mpiexec -np 4 ./EXERCISE_1

# Εκτέλεση Άσκησης 2 με 4 επεξεργαστές
mpiexec -np 4 ./EXERCISE_2
```
