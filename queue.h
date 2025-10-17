#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include "error_codes.h"
#include "graph.h"

typedef struct QueueNode QueueNode;

typedef struct QueueNode {
    Node *node;
    int level;
    QueueNode *next;
} QueueNode;

typedef struct Queue {
    QueueNode *head;
    QueueNode *tail;
    int len;
} Queue;

Err push(Queue *queue, Node *node, int level);
Err pop(Queue *queue, Node **node, int *level);
bool is_empty(Queue *q);
Err create_queue(Queue **queue);

#endif
