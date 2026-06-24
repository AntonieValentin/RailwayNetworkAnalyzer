# Railway Network Analyzer

A C project that models railway networks using graphs. The project has two separate parts: one simulates how railway segments degrade over time, and the other decides which railways should be kept while preserving as many shortest paths as possible.

The theme of the project is a historical railway system, but the implementation is mainly about graph representation, adjacency lists, path costs, and careful handling of dynamic data.

## Features

### Railway Wear Simulation

The first task works with a list of railway routes between cities. Each route is split into several segments, and every segment has a wear percentage.

For each simulated year:

* already damaged segments become more worn;
* clean segments can be affected by damaged neighboring segments;
* wear values are capped at 100%;
* after `K` years, the program prints the final state of every route;
* routes with an average wear below the accepted limit are listed as worth keeping.

This part also handles networks that are not fully connected.

### Railway Selection

The second task starts from a weighted, undirected railway network. Given a start city and a maximum number of railways that can be kept, the program chooses a subset of railways that preserves shortest path costs for as many cities as possible.

When multiple choices are possible, the selected railways prioritize the closest cities first. The final result is printed in the same order as the railways appeared in the input file.

## Input and Output

The program reads data from `tema3.in` and writes the result to `tema3.out`.

The executable receives one command-line argument:

```bash id="k172q0"
./tema3 1
./tema3 2
```

`1` runs the wear simulation task, while `2` runs the railway selection task.

## Building

To compile the project, run:

```bash id="8b9z0e"
make build
```

To remove generated files, run:

```bash id="jtsjde"
make clean
```

## Notes

The graph is represented using adjacency lists, which makes the solution easier to adapt for networks with many cities and routes. The implementation focuses on keeping the graph data consistent, computing route updates correctly, and freeing allocated memory at the end of the program.
