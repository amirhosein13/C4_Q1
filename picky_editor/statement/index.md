# Picky Editor

A **square** is a non-empty string of even length whose first half is identical to its second half.
For example, `aa`, `abab` and `abcabc` are squares. A string is **square-free** if none of its
contiguous substrings is a square.

You are using an editor that stores a string *S*, which is initially empty. The editor processes a
sequence of operations from left to right:

* A lowercase English letter means: *try* to append that letter to the end of *S*. If the resulting
  string is square-free, the letter is kept. Otherwise the operation is **rejected** and *S* is left unchanged.
* A hyphen (`-`) means: delete the last character of *S*. If *S* is empty, nothing happens.

A deletion removes a character that is currently in *S*; it does **not** undo the most recent operation.
A rejected append does not add any character that could later be deleted.

Find the final string after all operations.

## Implementation details

You should implement the following function:

```
std::string final_string(std::string ops)
```

* `ops`: the sequence of operations (lowercase letters and `-`), of length *n*.
* The function must return the final string *S* (return an empty string if *S* is empty).
* In each run, the function is called *T* times. Every call is an independent scenario that starts with an
  empty *S*, so make sure any global state is reset between calls.

Your file must be named `editor.cpp` and must `#include "editor.h"`. It must not read from standard input,
write to standard output, or contain a `main` function.

## Sample grader

The sample grader reads the input in the following format:

* line 1: *T*
* line 1 + *i* (1 ≤ *i* ≤ *T*): the string `ops` of the *i*-th call

For each call, the sample grader prints the returned string on a separate line, or a single hyphen (`-`) if
it is empty. The grader used for judging has the same input/output format.

## Constraints

* 1 ≤ *T* ≤ 3·10<sup>5</sup>
* 1 ≤ *n* ≤ 3·10<sup>5</sup> for every call
* The sum of *n* over all calls does not exceed 3·10<sup>5</sup>.
* `ops` consists only of lowercase English letters and `-`.

Time limit: **1.5 seconds**. Memory limit: **256 MiB**.

## Subtasks

| Subtask | Score | Additional constraints |
|:-:|:-:|:--|
| 1 | 5  | `ops` contains only the characters `a`, `b` and `-` |
| 2 | 10 | the sum of *n* does not exceed 300 |
| 3 | 20 | the sum of *n* does not exceed 20 000 |
| 4 | 30 | `ops` contains no `-` |
| 5 | 35 | no additional constraints |

## Example

Input (for the sample grader):

```
5
aa
abab-
--
abcabc
icpc-ec-shenyang
```

Output:

```
a
ab
-
abcab
icpeshenyang
```

The grader calls `final_string("aa")`, `final_string("abab-")`, `final_string("--")`,
`final_string("abcabc")` and `final_string("icpc-ec-shenyang")`, which return
`"a"`, `"ab"`, `""`, `"abcab"` and `"icpeshenyang"`.

* In the first call, the first `a` is kept and the second `a` is rejected, because `aa` is a square.
* In the second call, the second `b` is rejected (`abab` is a square). The deletion then removes the last
  character of the current string `aba`, leaving `ab`.
* In the third call, both deletions act on an empty string, so the result is empty and the grader prints `-`.
* In the fourth call, the last `c` is rejected because `abcabc` is a square.

This example is test `00-01` and is provided in the attachments together with the sample grader.
