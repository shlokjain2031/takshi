# Takshi

**Takshi** is a low-latency, open-source C++ library that connects to Binance’s real-time SBE (Simple Binary Encoding) market data streams.  
It decodes binary SBE messages and normalizes them into consistent C++ data structures for direct use in trading systems, analytics platforms, and other latency-sensitive applications.

---

## Features

**Real-time Binance SBE connectivity**  
**Binary SBE message parsing**  
**Normalized C++ data structures** for seamless downstream integration  
**Low-latency performance** fine tuned



---

## Installation

> **Note:** Initial MVP, active development ongoing!

**Clone and build:**

```bash
git clone https://github.com/yourusername/takshi.git
cd takshi
mkdir build && cd build
cmake ..
make
```

## Upcoming Features
-  Support for additional Binance SBE streams (order book snapshots, diff depth updates)
-  Sequencing & gap detection logic
-  Order book reconstruction and maintenance
- Performance tuning: CPU pinning, NUMA optimization
- Integration with ring buffers or lock-free queues for ultra-low-latency data dispatching
- Support for multiple symbols and dynamic subscriptions

