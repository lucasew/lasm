# AGENTS.md

## Tooling

- **Task Runner**: `mise` is used for all task execution.
- **Linting & Formatting**: `trunk` is used via `mise`.
- **CI**: Run `mise run ci` to verify the build.

## Convention

- Use `mise run <task>` to execute tasks.
- Keep `compile_commands.json` up to date if you add C files, or configure a build system.
