# Operating Systems (CMPS 455) Class Projects

## About

Class projects and files for Operating Systems (CMPS 455) in the Spring of 2008.

## Context

The assignments use the textbook *Operating System Concepts* by Abraham Silberschatz, Peter Baer Galvin and Greg Gagne. The assignment texts refer to the 7th edition and to its Java version. Andrew C. Lee was the instructor.

Each folder has the assignment text (`description*.pdf`), the documentation for the submission (`documentation.odt` and `documentation.pdf`) and the grading sheet (`grade.pdf`). The `javadoc` folders are generated from the code.

These files are from other sources:

- `proj1_shell/sources/shell.c` and `signal.c`: starting code given with the assignment.
- `proj2_task2/gnu/getopt` and `proj2_task3/gnu/getopt`: the Java port of GNU getopt by Aaron M. Renn, under the GNU LGPL (see `COPYING.LIB`).
- `proj2_task3/dowork`, `proj2_task3/dontwork` and `proj2_task3/philosophers/SleepUtilities.java`: examples from the textbook (Gagne, Galvin and Silberschatz, John Wiley & Sons).
- `proj3_task1/*.java` and `proj3_task1/tests`: the file system skeleton from the textbook's companion site.
- `proj3_task1/docs`: textbook pages about the file system project, and an earlier CMPS 455 midterm with outlined answers, from the instructor.
- `proj3_task2/file_attributes.jpg` and `file_control_block.jpg`: two textbook lecture slides.

## proj1_shell: Process management

A simple UNIX shell in C++ (`simple_sh.c`). The shell reads a command line, then uses `fork` and `execvp` to run the command in a child process, and the parent waits for the child. If the line ends with `&`, the command runs at the same time as the shell. The shell prints a line when each process starts and stops. The `cd` command changes the working directory. To exit, type `exit`, push Enter on an empty line, or push Ctrl-D.

The `solaris` folder has a C version of the shell.

Known problem: the function that makes the prompt (`get_path`) returns a pointer to a local string. The prompt shows correctly in a test run, but the result is not defined.

## proj2_task1: Threads

Two Java programs. Each program does its work in a different thread, and uses `join()` to wait for that thread.

- `Fibonacci n` prints the Fibonacci numbers from F(0) to F(n).
- `Primes n` prints the prime numbers up to n. It uses the sieve of Eratosthenes. `HashedSieveOfEratosthenes` and `StringSieveOfEratosthenes` are other versions of the sieve, and `Primes` does not use them.

## proj2_task2: Sleeping barber

A Java simulation of the sleeping barber problem that uses `synchronized` methods, `wait()` and `notify()`. The waiting room has a number of chairs and keeps the customers in a first-in, first-out queue. If no chair is available, the customer goes away. If no customer waits, the barber sleeps until a customer comes. The options set the number of chairs and the maximum times between customers, before the first check and for one haircut (`barbershop.Driver -?` shows them). The simulation does not stop until you push Ctrl-C.

## proj2_task3: Dining philosophers

A Java simulation of the dining philosophers problem (exercise 6.30 in the Java version of the textbook) that uses a `ReentrantLock` and `Condition` variables. All philosophers share one lock, and each philosopher has a condition variable. A hungry philosopher eats only when the two neighbors do not eat. The `-s` option sets the simulation step value (the maximum sleep time). The simulation continues until you stop it. Then it prints the number of simulation steps and how many times each philosopher ate.

The `dowork` and `dontwork` folders are the textbook examples that the assignment compares: locks and condition variables, and `synchronized` methods with `wait()` and `notify()`.

## proj3_task1: File system design

A design report (`part_1_report.pdf`) for the simple UNIX-like file system of the textbook project, which keeps its data on a simulated disk. The report gives the function of each class, how the classes work together, and the steps for `formatDisk()`, `shutdown()`, `create()` and `delete()`. This part had no implementation, so the Java files are the skeleton without changes. Its operations throw "not implemented".

## proj3_task2: File protection

A C++ prototype of file protection with the access control matrix model. The system has users and files, and each file has an access control list. Each entry in the list gives a user and a right: owner, read or write. Commands add and delete users, files and rights, change the current user and show the access control list of a file (`help` shows all commands). The program loads its state from a text file and can save it again. `disk` is a sample state file.

Known problem: the first menu prints "Error, invalid choice." after a valid choice, because the test of the choice is inverted. The program then continues correctly.

## Build and run

`build.sh` builds all projects into `build/`. It needs a C++ compiler and a JDK.

```bash
./build.sh
build/simple_sh                                          # proj1_shell
java -cp build/proj2_task1 Primes 100                    # proj2_task1
java -cp build/proj2_task1 Fibonacci 20
java -cp build/proj2_task2 barbershop.Driver -n 3        # proj2_task2, Ctrl-C to stop
java -cp build/proj2_task3 philosophers.Driver -s 1.0    # proj2_task3, Ctrl-C to stop
java -cp build/proj2_task3 dowork.TestIt
(cd proj3_task2 && ../build/file_protection)             # proj3_task2: choose 1, then load "disk"
```

The project makefiles are from the class system. Their `all` target copies the program into `~/bin`. The `solaris` version of the shell does not compile with current C compilers without changes.
