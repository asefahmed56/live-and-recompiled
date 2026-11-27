# House rules

These rules apply to all work in this repository, by people and by agents.

## This repository

1. Do not commit game files. This repository contains no part of the game.
2. Do not commit frame captures. The `tex_*.bmp` and `.hlsl` files in the `cap` folder are parts of the game.
3. Build the changed targets before each commit. Do not commit code that does not compile.
4. On macOS, build with `cmake --build out/build/macos --target xbe_recomp xbe_symbols setup Game_host`.

## Upstream repositories

1. Do all work in the forks under `asefahmed56`.
2. Do not push, open pull requests, comment or make other changes in an upstream repository, for example `Mabec-games`.
3. You can read an upstream repository and fetch from it.
4. Keep pushes to the upstream remote disabled in local clones.

## Commit messages

Use [Conventional Commits 1.0.0](https://www.conventionalcommits.org/en/v1.0.0/).

1. Write the first line as `<type>(<scope>): <description>`. The scope is optional.
2. Use `feat` for a new feature. Use `fix` for a bug fix.
3. Use a different type for other changes: `perf`, `refactor`, `docs`, `build`, `ci`, `test`, `style`, `chore` or `revert`.
4. Use a noun for the scope, for example `macos`, `renderer` or `kernel`.
5. Start the description with a verb in the imperative. Do not put a period at the end.
6. Put one blank line before the body. Put one blank line before the footers.
7. For a breaking change, put `!` before the colon, or add a `BREAKING CHANGE:` footer.
8. Make one commit for one type of change. If a change has two types, divide it into two commits.
9. Put trailers, for example `Co-Authored-By:`, in the footers.

## Pull requests

1. Write the pull request title as the first line of a Conventional Commits message.
2. Write the pull request body with the writing procedure below.

## Writing procedure

Use this procedure for commit messages, pull request bodies, review comments, issue comments and code comments.

1. Write the first draft in ASD-STE100 Simplified Technical English (STE).
2. Remove the details that the reader does not need, for example code references, line numbers, function names and
   file paths. Keep a detail only when the reader must find or use it.
3. Make the text shorter. Remove the words, the sentences and the repetition that do not add information.
4. Read the text again. Make sure that it is still STE.

## STE rules to use

- Write procedural sentences of 20 words or fewer. Write descriptive sentences of 25 words or fewer.
- Use the active voice.
- Write one instruction in each sentence. Use the imperative for instructions.
- Use one word for one meaning. Use the same term each time.
- Use approved words and technical names. Do not use idioms or slang.
- Use articles ("a", "the"). Do not omit them.
- Write paragraphs of six sentences or fewer.
- Use a numbered list for a sequence of steps.
