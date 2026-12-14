# -RECRIATIONAL-Async-Task-Manager# Async Task Manager in C

A learning project: a small library that accepts units of work, runs them concurrently without blocking the caller, tracks their state, and reports results.

The goal is **understanding, not production use**. Every design decision here is a chance to learn something about concurrency, memory ownership, and API design in C.

---

## Goals

- Understand how a worker pool, a thread-safe queue, and condition variables fit together.
- Practice disciplined memory ownership and error handling in C.
- Learn to find and fix race conditions and deadlocks with real tooling.
- Design a clean public API with opaque types and a clear header.

## Non-goals

- Maximum performance or lock-free data structures (maybe later).
- Cross-platform support beyond POSIX (Linux first).
- Replacing an existing library like libuv or a production thread pool.

---

## What It Should Do

### 1. Tasks
Each task has:
- A unique ID
- A function to run
- An argument/context for that function
- A state: `pending`, `running`, `completed`, `failed`, `cancelled`
- A slot for its result

**Open question to answer in the design:** who owns the argument and the result memory, the caller or the manager?

### 2. Submission (non-blocking)
- Callers submit a task and get a **handle** back immediately.
- Using the handle, callers can:
  - query the task's status
  - wait for it to finish
  - fetch its result

### 3. Queue
- Holds pending tasks until a worker is free.
- Safe under concurrent producers and consumers.
- **Decide:** bounded or unbounded? When full, should submit block, reject, or drop?

### 4. Worker Pool
- A fixed number of threads pulling tasks from the queue.
- Idle workers sleep (no busy-waiting).
- Clean startup and clean shutdown.

### 5. Synchronization
- Mutexes protect shared state.
- Condition variables signal "work available" and "task finished".
- Document which lock guards which data.

### 6. Completion Handling
- Wait on a single task.
- Wait on all tasks.
- Optional completion callback.

---

## Stretch Features

Work through these one at a time, after the core is solid.

- [ ] Task priorities
- [ ] Cancellation (pending tasks first; decide what cancelling a running task means)
- [ ] Timeouts
- [ ] Retries with a limit and optional backoff
- [ ] Task dependencies (DAG, with cycle detection)
- [ ] Delayed / scheduled tasks (timer heap)
- [ ] Graceful shutdown (drain the queue) vs. immediate shutdown
- [ ] Event-loop variant using `poll`/`epoll` to compare against the thread model

---

## Milestones

- [ ] **M1:** Single-threaded queue that runs tasks sequentially
- [ ] **M2:** Thread-safe queue
- [ ] **M3:** Worker pool
- [ ] **M4:** Task handles, status queries, and wait
- [ ] **M5:** Shutdown handling
- [ ] **M6:** Priorities, cancellation, timeouts, retries
- [ ] **M7:** Stress tests and sanitizer clean runs

---

## Suggested Project Layout

```
async-task-manager/
├── README.md
├── Makefile
├── include/        public headers (the API)
├── src/            implementation (private details)
├── tests/          unit and stress tests
├── examples/       small programs using the library
└── docs/           design notes, lock ordering, learning log
```

---

## Testing & Tooling

- **ThreadSanitizer** (`-fsanitize=thread`) for data races
- **AddressSanitizer** (`-fsanitize=address`) for memory errors
- **Valgrind** for leaks
- Compile with strict warnings (`-Wall -Wextra -Wpedantic`)

**Stress test checklist**
- Thousands of tasks, many producer threads
- Random task durations
- Every task runs **exactly once**: none lost, none duplicated
- Shutdown while tasks are in flight
- No leaks and no sanitizer reports

---

## Design Notes to Write Down

Keep these in `docs/` as you go. Writing them is part of the learning.

- Which mutex protects which data
- Lock ordering rules (to avoid deadlock)
- Task lifecycle and valid state transitions
- Memory ownership rules for tasks, arguments, results, and the pool
- Error-handling convention (return codes, cleanup paths)
- Behavior on queue full, cancel, and shutdown

---

## Concepts This Project Teaches

- Race conditions, deadlocks, lost wakeups, spurious wakeups
- Why condition waits always happen inside a loop
- Opaque structs and separating interface from implementation
- Consistent error handling and cleanup in C
- Thread lifecycle: create, join, detach

---

## Reading List

- *Programming with POSIX Threads*, David Butenhof
- *The Linux Programming Interface*, Michael Kerrisk (threads and I/O multiplexing chapters)
- `man pthread_mutex_lock`, `man pthread_cond_wait`
- *Beej's Guide to Network Programming* (if you build the event-loop variant)

---

## Learning Log

Use this section to record what broke, what you fixed, and what you finally understood.

| Date | What I built | What went wrong | What I learned |
|------|--------------|-----------------|----------------|
|      |              |                 |                |

---

## License

Personal learning project. Choose a license if you decide to publish it.