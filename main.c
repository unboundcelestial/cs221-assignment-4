#include <stdio.h>
#include <stdlib.h>
#include "bubsort.h"

/* Made by <redacted> (unboundcelestial), as a submission for Assignment 4 of my CS221 course.
 * Claude (https://claude.ai) was used for research as well as to explain how certain functions and syntax work, and
 * also to write unit tests and aid in solving bugs. However, all the code was written entirely by myself.
 * Additionally, I made use of the IDE CLion, by JetBrains.
 * This file was created on the date 5/12/2026.
 */

int main(int argc, char *argv[])
{
    /* Gets and validates input for the bubsort (bubble sort) function, and then prints the sorted array. The first
     * argument should be either A (for ascending) or D (for descending) to indicate the sort direction, followed by
     * between 1 and 32 integers. Negative values are accepted, but extremely large or small numbers are not covered and
     * may lead to unexpected behavior (e.g. under/overflow). Plan accordingly.
     * Exit codes:
     *   0: Successful execution
     *   1: Invalid input
     */

    /* This usage message will be printed if the user encounters an error. I'd make a function to do that automatically,
     * but due to the assignment's rules, that would require adding another file, which adds unnecessary complexity.
     */
    const char USAGE_MESSAGE[] =
        "Usage: bubsort [A, D] list_of_numbers\n"
        "  A: sorts ascending\n"
        "  D: sorts descending\n"
        "  list_of_numbers: up to 32 integers to be sorted, may be negative\n\n"
        "bubsort requires one of A or D as the first argument, and at least one integer to sort, up to a maximum of 32. "
        "Please ensure that your input adheres to this syntax, or you will see this message again.";

    const int FIRST_NUMBER_INDEX = 2;
    const int NUMBER_OF_NUMBERS = argc - 2;

    /* I'm forbidden from using a #define for this, but using a const int here would make this a variable-length array,
     * which would lead to my compiler putting up an error. I discussed this with Claude, and this seemed like the best
     * option. If you want to change the maximum number of values this program will sort, you can accomplish that by
     * changing the value in the enum.
     */
    enum {MAX_NUMBERS_ACCEPTED=32};
    int numbers[MAX_NUMBERS_ACCEPTED] = {0};

    char sort_type = '\0';

    /* This statement ensures enough arguments are present. */
    if (3 > argc)
    {
        fputs(USAGE_MESSAGE, stderr);
        return 1;
    }

    /* This statement ensures there weren't too many arguments passed to the function. */
    if (2 + MAX_NUMBERS_ACCEPTED < argc)
    {
        fputs(USAGE_MESSAGE, stderr);
        return 1;
    }

    /* This section validates the first argument, which should be either A for ascending, or D for descending. Any other
     * value will lead to the usage being printed and the program exiting with a code of 1.
     */
    if ('\0' != argv[1][1])
    {
        fputs(USAGE_MESSAGE, stderr);
        return 1;
    } else if ('A' == argv[1][0])
    {
        sort_type = 'A';
    } else if ('D' == argv[1][0])
    {
        sort_type = 'D';
    } else
    {
        fputs(USAGE_MESSAGE, stderr);
        return 1;
    }

    /* This function transfers the numbers in argv into the numbers array, throwing an error in case of an invalid
     * input.
     */
    for (int index = FIRST_NUMBER_INDEX; index < argc; index++)
    {
        /* atoi will return 0 if it encounters invalid input, so I manually check if the value is equal to 0. If the
         * value *isn't* equal to 0, but atoi returns 0, I know there's a problem.
         */
        if ('0' == argv[index][0] && '\0' == argv[index][1])
        {
            numbers[index - FIRST_NUMBER_INDEX] = 0;
        } else
        {
            int current_value_as_int = atoi(argv[index]);
            if (current_value_as_int == 0)
            {
                fputs(USAGE_MESSAGE, stderr);
                return 1;
            } else
            {
                numbers[index - FIRST_NUMBER_INDEX] = current_value_as_int;
            }
        }
    }

    bubsort(numbers, NUMBER_OF_NUMBERS, sort_type);

    /* This loop prints the sorted numbers. */
    for (int index = 0; index < NUMBER_OF_NUMBERS; index++)
    {
        printf("%d\n", numbers[index]);
    }

    return 0;
}
