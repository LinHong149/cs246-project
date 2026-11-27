# CS246 Fall 2026 Final Project

> Private course project. Do not make this repository public.

## Deadlines
- **Due Date 1** (Fri Nov 27, 5:00 pm): `uml.pdf`, `plan.pdf`
- **Due Date 2** (Fri Dec 4, 5:00 pm): all code + `Makefile`, `uml-final.pdf`, `design.pdf`

## Building
Build on the UW student environment (`linux.student.cs.uwaterloo.ca`), which has the course compiler:

```bash
make
```

Marmoset must be able to build the submission with plain `make`. If it doesn't compile, the demo can't go ahead.

## Team workflow
Never commit straight to `main`. For each feature:

```bash
git checkout main
git pull origin main
git checkout -b feature/your-task-name
# ...code...
git add <files>
git commit -m "Describe what you changed"
git push -u origin feature/your-task-name
```

Then open a pull request on GitHub to merge into `main`.

## Bonus reminder
For the no-manual-memory-management bonus, use smart pointers and STL containers only. The word *delete* must not appear anywhere in the source, **including comments**, because Marmoset greps for it.
