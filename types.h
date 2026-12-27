#ifndef TYPES_H
#define TYPES_H

typedef unsigned int uint;

/* Status will be used in fn. return type */
typedef enum
{
    e_failure,
    e_success
} Status;

typedef enum
{
    e_view,
    e_edit,
    e_unsupported
} OperationType;

#endif
