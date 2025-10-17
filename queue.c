#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

Err push(Queue *queue, Node *node, int level) {
    if (queue == NULL) {
        return ERR_EMPTY_QUEUE;
    }
    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        return ERR_MEM;
    }

    newNode->node = node;
    newNode->level = level;
    newNode->next = NULL;
    
    if (queue->tail == NULL) {
        queue->head = newNode;
        queue->tail = newNode;
    } else {
        queue->tail->next = newNode;
        queue->tail = newNode;
    }
    queue->len++;
    return ERR_OK;
}

Err pop(Queue *queue, Node **node, int *level) {
    if (!queue || !queue->head) {
        return ERR_EMPTY_QUEUE;
    }
    QueueNode *temp = queue->head;
    queue->head = queue->head->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    *node = temp->node;
    *level = temp->level;

    free(temp);
    queue->len--;
    return ERR_OK;
}

bool is_empty(Queue *q) {
    return q->head == NULL;
}

Err create_queue(Queue **queue) {
    *queue = (Queue *)malloc(sizeof(Queue));
    if (*queue == NULL) return ERR_MEM;
    (*queue)->head = (*queue)->tail = NULL;
    (*queue)->len = 0;
    return ERR_OK;
}
