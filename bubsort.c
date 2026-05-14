/* Created by <redacted> (unboundcelestial) on 5/13/26. Contains an implementation of the bubble sort algorithm. Only
 *   intended for use with integers; anything else might break.
 * Arguments:
 *   numbers: an array of integers to be sorted
 *   array_size: an integer containing the size of numbers. Only this many items will be sorted, and if this value is
 *     larger than the size of numbers, the program will likely break. Use with caution.
 *   sort_type: a char, either 'A' or 'D', indicating either an ascending or descending sort direction, respectively.
 * Note that this function **does not** handle input validation; in this project, that is handled by main.c. Be very
 *   careful when using this function in another project, as it's likely to break if it gets invalid input.
 */


#include "bubsort.h"

void bubsort(int numbers[], int array_size, char sort_type)
{
    const int SORT_ASCENDING_FLAG = (sort_type == 'A') ? 1 : 0;
    for (int pass_number = 0; pass_number < array_size; pass_number++)
    {
        /* This variable tracks if we swapped any values during this passthrough. If we don't, then we can exit early.
         */
        int swapped = 0;
        for (int index = 0; index < array_size - pass_number - 1; index++)
        {
            /* This logic looks very scary, but what I'm fairly certain it does is just invert the comparison if
             * SORT_ASCENDING_FLAG is false. */
            if ((numbers[index] > numbers[index + 1] && SORT_ASCENDING_FLAG)
                || (numbers[index] < numbers[index + 1] && !SORT_ASCENDING_FLAG))
            {
                /* In C, swapping requires a temporary variable, unless there's some swap function I'm not aware of. */
                swapped = 1;
                int temp = numbers[index];
                numbers[index] = numbers[index + 1];
                numbers[index + 1] = temp;
            }
        }
        /* If no swaps have been done this iteration, the list is done being sorted. */
        if (0 == swapped)
        {
            break;
        }
    }
}
