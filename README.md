# Linked List

A C program that implements a queue and a stack with two backends at the same time — an array (contiguous) backend and a linked-list backend — and keeps both in sync, so their outputs can be compared.

## Features
- Queue and stack implemented with arrays (capacity 100)
- Queue and stack implemented with a singly linked list (dynamic nodes)
- Commands:
  - `ADD x` — enqueue `x`
  - `SERVE` — dequeue the front element and push it onto the stack
  - `REOPEN` — pop the stack top and enqueue it again
- `SERVE: NOT Possible` / `REOPEN: NOT Possible` when the queue/stack is empty
- Final state printed for all four structures: Array Queue, Linked Queue, Array Stack, Linked Stack

## Input Format
```
n q
<n initial queue elements>
<q commands, one per line>
```

## How to Run
```bash
gcc linked_list.c -o linked_list
./linked_list
```

## Sample Input
```
3 4
1 2 3
SERVE
ADD 4
REOPEN
SERVE
```

## Sample Output
```
Array Queue: 3 4 1
Linked Queue: 3 4 1
Array Stack: 2
Linked Stack: 2
```

The array and linked-list outputs match, showing both backends behave the same.

## Author
Aslam Hossain (ID: 221902267)
Course: CSE206 - Data Structure Lab
