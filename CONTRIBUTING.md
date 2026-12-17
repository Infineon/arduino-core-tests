# Contributing

Thanks for your interest in contributing to arduino-core-tests!

We welcome improvements of all sizes, from typo fixes to new tests. The best
way to start is to align early with the maintainers so everyone agrees on
scope, intent, and approach.

1. Start by aligning on scope through a GitHub [issue](https://github.com/Infineon/arduino-core-tests/issues).
2. Follow the design guidelines in the [README](./README.md#contributing) when adding or modifying tests.
3. Follow the [commit message conventions](#commit-message-conventions) below.
4. Ensure your changes pass the CI checks.
5. Follow the [Code of Conduct](./CODE_OF_CONDUCT.md) in all interactions.
6. Submit your changes via a GitHub [pull request](https://github.com/Infineon/arduino-core-tests/pulls).
7. Be ready to iterate on your changes based on feedback from maintainers and the community.

## Commit Message Conventions

This project follows a [MicroPython-inspired commit](https://github.com/micropython/micropython/blob/master/CODECONVENTIONS.md#git-commit-conventions)
style rather than the default Conventional Commits preset.

### Header Format

Commit headers should look like:

```text
path/to/file: Capitalized sentence description.
```

Examples:

```text
README: Update missing links to tests.
tests/spi: Migrate spi test to ottunity for PSOC6.
.github/workflows: Add commit message check workflow.
```

The subject should:

- start with a capital letter
- be written as a sentence
- end with a period
- be kept short and descriptive

A detailed description can be added in the body of the commit message,
separated from the header by a blank line.

Lines in the header and body must not exceed 78 characters.

### Signed-off-by Requirement

All commits must include a `Signed-off-by:` trailer.

Example:

```text
tests/wire: Fix something.

Signed-off-by: Jane Doe <jane@example.com>
```

Use `-s` to add it automatically:

```bash
git commit -s -m "tests/wire: Fix something."
```

### Validation

These rules are enforced by [commitlint](https://commitlint.js.org/) in the
[Commit check](./.github/workflows/commit-check.yml) workflow, using the
configuration in [commitlint.config.js](./commitlint.config.js). Only the
commits introduced by a push or pull request are checked.

To check your commits locally before pushing (requires Node.js):

```bash
npx -y -p @commitlint/cli commitlint --from origin/main --to HEAD --config commitlint.config.js
```
