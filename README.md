# Booths-Algorithm-Implementation
# The Great Multiplication Race 🏁
### A C++ Benchmark of Hardware vs. Software

Ever wonder what *really* happens when you ask a computer to multiply two numbers?

We all use the `*` operator in C++, but that's a *Ferrari*. It's a single, blazing-fast hardware instruction (like `IMUL`) that the CPU's designers etched directly into silicon.

This project asks a simple question: "What if we had to build our own multiplier from scratch, using only basic `if` statements, `+`, and bit shifts?"

So, we built two software engines and raced them against the Ferrari.

## The Contenders

1.  **The "Hardware" (`*` operator):** The undisputed champion. A single CPU instruction. It's the final boss.
2.  **The "Dumb" Way (`simpleShiftAdd`):** The algorithm you learned in grade school. To get 5 x 7, it literally does `7 + 7 + 7 + 7 + 7` (but in binary). It's simple, it's honest, and its speed depends on how many "1"s are in the multiplier.
3.  **The "Smart" Way (`boothsAlgorithm`):** The "clever" challenger. This is Booth's algorithm. Instead of just adding, it scans the bits of the multiplier and can decide to add, **subtract**, or do *nothing at all*. It's designed to be smarter and faster, especially with long strings of 1s.

## How to Run the Race

1.  **Clone it:**
    ```bash
    git clone [https://github.com/zoro-06/booths-algorithm.git](https://github.com/zoro-06/booths-algorithm.git)
    cd booths-algorithm
    ```

2.  **Compile it:**
    * Use optimizations (`-O2`) so we give our software a fighting chance.
    ```bash
    g++ -O2 booths_algorithm.cpp -o booths_algo
    ```

3.  **Run it:**
    ```bash
    ./booths_algo
    ```

## The "Aha!" Moment: The Race Results

Here's a snapshot from one of our test runs, multiplying two large numbers 100 million times:

<img width="449" height="352" alt="image" src="https://github.com/user-attachments/assets/1fbbc13a-6473-41eb-ae0e-41152917b2f8" />

*(Wait... in our other test, `Shift-and-Add (Dumb)` was **faster** than Booth's! What's going on?)*

## The Verdict: Why "Smart" Isn't Always "Fast"

This is the entire point of the project.

**The "Dumb" (Shift-and-Add) algorithm is simple:** It only cares how many `1`s are in the multiplier.
**The "Smart" (Booth's) algorithm is complex:** It *hates* "spiky" numbers, but *loves* smooth ones.

* **Booth's WORST Nightmare:** A number like `...01010101`. This is "spiky." Every bit is a 0-to-1 or 1-to-0 transition, forcing Booth's to do an operation *every single time*.
* **Booth's Dream:** A number like `...01111110`. This is "smooth." The "dumb" algorithm would add 7 times. Booth's handles this in just **two** operations (one subtraction at the start of the 1s, one addition at the end).

**So, what did we prove?**

1.  **Hardware is King:** Your CPU's `*` operator is a monster. It's over 100 times faster than our *fastest* software version. Never take it for granted.
2.  **"Smart" is not a synonym for "Fast":** Booth's algorithm is *conditionally* faster. We proved that an algorithm's efficiency is not just in the code, but in how it handles the *data* you give it.

And *that* is the core of algorithm analysis.
