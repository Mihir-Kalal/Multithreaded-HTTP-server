# Benchmark Results
## Pool Size: 1
```
Running 10s test @ http://localhost:8080/
  4 threads and 50 connections
  Thread Stats   Avg      Stdev     Max   +/- Stdev
    Latency    61.98ms    2.96ms  69.59ms   98.45%
    Req/Sec   193.31     21.46   242.00     69.25%
  7732 requests in 10.05s, 0.89MB read
Requests/sec:    769.48
Transfer/sec:     90.92KB
```

## Pool Size: 4
```
Running 10s test @ http://localhost:8080/
  4 threads and 50 connections
  Thread Stats   Avg      Stdev     Max   +/- Stdev
    Latency    15.52ms    3.78ms  56.20ms   96.46%
    Req/Sec   771.00     58.57     0.89k    90.25%
  30741 requests in 10.04s, 3.55MB read
Requests/sec:   3061.68
Transfer/sec:    361.78KB
```

## Pool Size: 8
```
Running 10s test @ http://localhost:8080/
  4 threads and 50 connections
  Thread Stats   Avg      Stdev     Max   +/- Stdev
    Latency     7.47ms    3.19ms  53.98ms   97.50%
    Req/Sec     1.49k   253.07     1.65k    89.22%
  24857 requests in 10.06s, 2.87MB read
  Socket errors: connect 48, read 0, write 0, timeout 0
Requests/sec:   2471.62
Transfer/sec:    292.06KB
```

## Pool Size: 16
```
Running 10s test @ http://localhost:8080/
  4 threads and 50 connections
  Thread Stats   Avg      Stdev     Max   +/- Stdev
    Latency     1.48ms    1.32ms  34.07ms   98.92%
    Req/Sec   603.67     99.89   707.00     90.29%
  6200 requests in 10.09s, 732.62KB read
  Socket errors: connect 47, read 0, write 0, timeout 0
Requests/sec:    614.34
Transfer/sec:     72.59KB
```

## Pool Size: 32
```
Running 10s test @ http://localhost:8080/
  4 threads and 50 connections
  Thread Stats   Avg      Stdev     Max   +/- Stdev
    Latency     1.88ms    3.16ms  63.92ms   99.21%
    Req/Sec     2.99k     2.74k    6.46k    62.03%
  47107 requests in 10.08s, 5.44MB read
  Socket errors: connect 47, read 0, write 0, timeout 0
Requests/sec:   4674.80
Transfer/sec:    552.39KB
```

## Pool Size: 64
```
Running 10s test @ http://localhost:8080/
  4 threads and 50 connections
  Thread Stats   Avg      Stdev     Max   +/- Stdev
    Latency     1.83ms    4.94ms 126.49ms   99.19%
    Req/Sec     5.32k     2.34k    7.64k    81.44%
  89104 requests in 10.03s, 10.28MB read
  Socket errors: connect 48, read 0, write 0, timeout 0
Requests/sec:   8883.05
Transfer/sec:      1.03MB
```

