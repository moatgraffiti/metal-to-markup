# Contributing

Thanks for taking a look! Suggestions from all experience levels are welcome, and "I didn't understand this part" is useful feedback.

## Share an idea or report a problem

[Open an issue](../../issues/new/choose). For a bug, include your operating system, the command you ran and what it printed.

The projects marked 📝 in the [README](README.md) are still plans, so ideas about their `PROPOSAL.md` files are especially helpful.

## Send a change

Small fixes (typos, clearer wording, obvious bugs) can go straight to a pull request. For anything bigger, such as a new feature or building one of the proposed projects, please open an issue first so we can agree on the idea before you spend time on it.

1. Fork the repo and make your change on a branch.
2. Check that the project you changed still works:

   | Project | Check |
   |---|---|
   | `00-verilog-one-gate` | `make` (every line should say "all … cases correct") |
   | `01-c-shellfish` | `make run`, then try a pipe, a redirect and `xray` |
   | `02-cpp-sandstorm` | `make run`, then press `D` for the demo scene |

3. Open a pull request saying what you changed and why.

## What fits this project

- **Small and readable.** Someone new to the language should be able to follow the code.
- **True to the language.** Each project should show what its language is known for.
- **Few dependencies.** Say why any new one is needed, and link to its official source.
- **Original work.** Only send code, text, images or data that you made or that has a license allowing it, and credit the source.

Contributions are shared under the repo's [MIT license](LICENSE). Please be kind and assume good intentions.
