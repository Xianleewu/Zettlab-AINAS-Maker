# Wiki Maintenance

This repository uses a repository-first documentation model:

- Markdown files under `docs/` are the source of truth.
- `README.md` is the public landing index.
- `wiki/` contains lightweight pages that can be copied or synchronized to a GitHub Wiki.

## Why keep Wiki pages short

Duplicating full tutorials in both `docs/` and Wiki pages creates translation drift and stale content. Wiki pages should mostly contain:

- language switching links
- topic indexes
- shared case indexes
- links back to repository Markdown files

## Adding a new tutorial

1. Add the tutorial under `docs/<language>/<topic>/`.
2. Add it to `docs/<language>/README.md`.
3. If it is important, add it to the root `README.md`.
4. If it should be discoverable from the Wiki, add a link to the matching `wiki/*-Home.md`.

## Adding a new language

1. Create `docs/<language-code>/README.md`.
2. Mirror the topic directories used by `docs/zh/`.
3. Add the language to the root `README.md`.
4. Add a Wiki home page, for example `wiki/Fr-Home.md`.

