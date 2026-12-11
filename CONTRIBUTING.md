# Contributing

This repo is meant to be used, and improved, by every year that takes the module.
Contributions are very welcome.

## Easy ways to help

- **Something unclear?** Open an issue with the "Something's unclear" template and say which
  chapter and which part. If it confused you, it will confuse someone else.
- **Found a bug or a wrong answer?** Open an issue with the "Bug" template, or fix it in a pull request.
- **Add an exam-style question** to a chapter's `QUESTIONS.md`, with a full answer.
- **Add an exercise:** a function in `include/`, a stub in `exercises/`, a solution in
  `solutions/` and checks in `tests/`.

## Rules

1. **Everything must be your own work.** Do not add lecture slides, lecture code, lab sheets,
   lab solutions or real past exam questions. Write your own examples on the same topics.
2. **No answers to graded assignments.**
3. **`make check-solutions` must pass** from the top folder (GitHub runs it automatically on
   Linux and macOS for every pull request).
4. Keep the style: short functions, comments that explain *why*, plain English.

## Making a pull request

```
git checkout -b fix-queue-explanation
# edit files
make check-solutions
git commit -am "Clarify the empty-queue case in chapter 02"
git push -u origin fix-queue-explanation
```

Then open the pull request on GitHub.
