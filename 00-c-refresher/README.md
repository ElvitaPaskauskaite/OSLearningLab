# 00 - C refresher: pointers and pass-by-reference

Every data structure, process and thread in this course is handled through
pointers. Get comfortable here first and everything later gets easier.

## You'll be able to

- Explain why a function can't change its caller's variable unless you pass a pointer.
- Use `&` (address of) and `*` (value at) correctly, and read `int **` without panicking.
- Explain why stack and list functions are called like `push(&top, 5)`.
- Use structs and the `->` arrow.

**Before you start:** first-year C (variables, loops, functions, arrays). **Time:** 2-3 hours.

> [!TIP]
> **How to work through this chapter**
> 1. **Read** this page.
> 2. **Run** the examples: `make run`. Compare the output with the code in `examples/`.
> 3. **Break** them on purpose (see "Break it" below).
> 4. **Write** the code in `exercises/`. After each function, run `make check` until every test says `[PASS]`.
> 5. **Practise** with [QUESTIONS.md](QUESTIONS.md) on paper, then open the answers.

## The idea in 5 minutes

C **always passes a copy** of each argument. If you pass `x`, the function gets
its own copy of the number. If you pass `&x` (the *address* of `x`), the function
gets a copy of the address, and through that address it can reach the original.

```
main:  x = 1  (lives at 0x100)          swap_pointers(&x, &y)
                                         a = 0x100  ---> x
       *a = 5   means "go to 0x100 and store 5 there", so x becomes 5
```

The same rule applies to pointers themselves. To make a function change the
caller's **pointer** (e.g. the `top` of a stack), pass the pointer's address:

```
StackNode *top = NULL;        top is a pointer
push(&top, 5);                &top is a StackNode **  (pointer to the pointer)

void push(StackNode **topPtr, int v) {
    ...
    *topPtr = newNode;        changes the caller's top
}
```

```mermaid
flowchart LR
    pp["topPtr (StackNode **)"] --> top["top (StackNode *)"] --> node["node {data, next}"]
```

## Walk through the examples

Do them in order. For each one: run it, open its code, and check you can explain the output.

> [!TIP]
> Run these from this chapter's folder. Run each example, then open its code with `view` (vim, read-only). To get back to the Terminal: press `Esc`, type `:q`, press Enter. `:q` only works inside vim.

**1. Pass by value vs by reference**

```
make run EX=01_pass_by_value
```
```
view examples/01_pass_by_value.c
```

What to notice: `swap_copies` swaps its own copies, so `x` and `y` don't change. `swap_pointers(&x, &y)` gets their addresses and changes the originals. The two addresses are 4 bytes apart: one `int` each.

**2. Changing a pointer inside a function (`int **`)**

```
make run EX=02_double_pointer
```
```
view examples/02_double_pointer.c
```

What to notice: `make_box_wrong(box, 42)` gets a copy of the pointer, so `box` stays `0x0` (NULL). `make_box(&box, 42)` gets the pointer's address, so it can point `box` at new memory. That's why stacks and lists use `push(&top, 5)`.

**3. Structs, arrays and pointer arithmetic**

```
make run EX=03_structs_and_arrays
```
```
view examples/03_structs_and_arrays.c
```

What to notice: `marks` and `&marks[0]` are the same address, and `&marks[1]` is 4 bytes further on. `add_bonus` changes the struct through a pointer with `->`.

## Break it

1. In `examples/02_double_pointer.c`, change `make_box(&box, 42)` to `make_box(box, 42)`.
   Run `make`. Read the warning: the compiler expected `int **` but got `int *`.
2. Delete `free(box);`. The program still runs. The memory is never returned, which is
   a **leak**: harmless here, fatal in a server that runs for weeks.
3. In `03_structs_and_arrays.c`, print `sizeof(values)` inside `total`. You get 8, not 12:
   inside a function, an array parameter is just a pointer.

## Exercises

Open `exercises/pointers.c` and replace each TODO. The exact rules are in
`include/pointers.h`. Then:

```
make check
```

> [!NOTE]
> **Your first `make check` is supposed to fail.** You haven't written anything yet, so you'll see
> lines like these, ending with `make: *** [check] Error 1`:
>
> ```
>   [FAIL] x: expected 9, got 3
>          hint: swap must change the caller's variables: use *a and *b
> ```
>
> Read it as: the test set `x = 3`, called your `swap`, and expected `x` to become 9. Each
> `[FAIL]` names the check, what it expected, what it got, and a hint.

**Your first exercise, step by step:**

1. Open the file: `vim exercises/pointers.c` (or `open -e exercises/pointers.c` for TextEdit on a Mac).
2. Find `swap`. Delete the placeholder line `(void)a; (void)b;`. It only stops "unused variable"
   warnings until you write real code.
3. Write the swap in its place. `examples/01_pass_by_value.c` shows how.
4. Save, then run `make check`. The two `swap` failures disappear.

Do the same for each function until you see `[PASS] 00 pointers`. Stuck? Read the hint, then the
example programs, and only then `solutions/pointers.c`.

## Common mistakes

- Writing `pp = malloc(...)` instead of `*pp = malloc(...)`: only the copy changes.
- Using `*p` when `p` is NULL: a crash (segmentation fault).
- Using memory after `free`, or freeing it twice.
- Returning the address of a local variable: it disappears when the function returns.

## Exam practice

See [QUESTIONS.md](QUESTIONS.md).

## Go further

*Operating Systems: Three Easy Pieces* (free at ostep.org), chapter 14 "Interlude: Memory API".
