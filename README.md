# Mini Order Book Simulator

A simplified **multi-threaded order book simulator** in C++ demonstrating key principles of **low-latency trading systems**. This project is designed for learning and interview purposes.  

---

## Features

- Implements a basic **order book** with **buy** and **sell orders**.  
- Uses a **thread-safe queue** to handle concurrent orders safely.  
- Demonstrates **multithreading** using `std::thread`.  
- Matches orders based on **price and quantity**.  
- Prints matched orders to the console in real-time.  

---

## Technologies

- **C++11**  
- **Multithreading (`std::thread`)**  
- **Mutexes and Condition Variables (`std::mutex`, `std::condition_variable`)**  
- **Linux / Windows Compatible**  
- Standard C++ STL containers (`vector`, `queue`)  

---

## How It Works

1. Orders are generated and pushed into a **thread-safe queue**.  
2. Worker threads fetch orders from the queue and **process them**.  
3. Orders are matched in the **order book** if a buy price ≥ sell price.  
4. Matched orders are printed with **order IDs, quantity, and execution price**.  

---

### Compile
g++ -std=c++11 MiniOrderBookSimulator.cpp -o orderbook -pthread

### Run
./orderbook

### Sample Output
Matched Order: BUY 1 with SELL 2 | Qty: 3 | Price: 110

Matched Order: BUY 3 with SELL 4 | Qty: 2 | Price: 105

...

All orders processed.
