# Shiva_Kumar_vectorforge_learning_phase
# Mini-VectorForge

## Features According to my implementation

- **Vector Storage:**Insert, delete and clear vectors using unique IDs.And if the ID is redundant it auto updates the values.
- **Distance Metrics:** Euclidean distance, Cosine distance and Dot Product.
- **Top-K Search:** Retrieve the K most similar vectors.
- **Persistent Logging:** Log INSERT, UPDATE, DELETE and CLEAR operations.
- **Crash Recovery:** Reconstruct the vector store by replaying log entries.
- **Command-Line Interface:** Interact with the engine through simple CLI commands.

## Project Architecture

The project follows a modular OOP design:

- **VecStore:** Manages vector storage and operations.
- **Distance:** Implements different distance metrics using inheritance and polymorphism.
- **Search:** Performs Top-K similarity search using a priority queue.
- **Logger:** Handles disk-based logging and recovery.
- **VectorEngine:** Integrates all components.
- **Main:** Provides the command-line interface.

## Technologies Used

- C++17
- STL (unordered_map, vector, priority_queue)
- Object-Oriented Programming
- File Handling (ifstream, ofstream)
- Git and GitHub

## Clone the repository

```bash
git clone MY_GITHUB_REPOSITORY_URL
cd Shiva_Kumar_vectorforge_learning_phase
```

## Build the CLI application

```bash
g++ -std=c++17 -Iheaders source/*.cpp -o vectorforge
```

## Run the application

```bash
./vectorforge.exe
```


## CLI Commands

| Command | Description |

| INSERT | Insert a new vector |
| UPDATE | Update an existing vector |
| DELETE | Delete a vector by ID |
| SEARCH | Find the top-K similar vectors |
| SHOW | Display stored vectors |
| CLEAR | Clear the vector store |
| RECOVER | Restore vectors from the log |
| QUIT | Exit the application |

### Example

```text
INSERT 1 1 2
INSERT 2 2 3
INSERT 3 5 5

SEARCH 2 1 2 E

SHOW
QUIT
```

Search metric options:

- `E` – Euclidean distance
- `C` – Cosine distance
- `D` – Dot Product

All metrics use the convention that a smaller score indicates a closer match.

## Running Tests

The project contains separate test programs for verifying distance calculations, Top-K search, update/delete operations and edge cases.
Compile and run test independently.

### Distance tests

```bash
g++ -std=c++17 -Iheaders tests/autotest.cpp -o autotest
```

```bash
./autotest.exe
```

## Persistence and Recovery

The engine maintains a log file at `data/log.txt`.

Operations are appended to the log. During recovery, the engine replays the operations in order to reconstruct the vector store.

## Author

Developed by Shiva Kumar as a part of learning_phase of VectorForge