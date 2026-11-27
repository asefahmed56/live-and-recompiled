# House rules

These rules apply to all work in this repository, by people and by agents.

## This repository

1. Do not commit game files. This repository contains no part of the game.
2. Do not commit frame captures. The `tex_*.bmp` and `.hlsl` files in the `cap` folder are parts of the game.
3. Build the changed targets before each commit. Do not commit code that does not compile.
4. On macOS, build with `cmake --build out/build/macos --target xbe_recomp xbe_symbols setup Game_host`.
5. The CI builds the game with the pinned Zig on Linux and Windows, and with Apple clang on macOS.

## Upstream repositories

1. Do all work in the forks under `asefahmed56`.
2. Do not push, open pull requests, comment or make other changes in an upstream repository, for example `Mabec-games`.
3. You can read an upstream repository and fetch from it.
4. Keep pushes to the upstream remote disabled in local clones.

## Code

### Skills

Claude Code agents: load these skills before you write or change code.

1. Load `fullstack-dev-skills:cpp-pro` for all C++ code.
2. Load `agent-skills:incremental-implementation` for a change to more than one file.
3. Load `agent-skills:test-driven-development` for new logic. Write a small test or an assert-based check for it.
4. Load `agent-skills:debugging-and-error-recovery` when a build or a test fails.
5. Load `agent-skills:performance-optimization` for a change that you make for speed. Measure before and after the change.
6. Load `agent-skills:source-driven-development` before you use a platform API, for example Vulkan, Metal, macOS or Win32. Read the official documentation first.
7. Load `agent-skills:code-simplification` and `agent-skills:code-review-and-quality` before each commit.
8. Load `agent-skills:git-workflow-and-versioning` for commits and branches.

If a skill does not agree with this file, obey this file.

### General

1. Use the style of the code near your change.
2. Write C++20. The build sets C++20 for all targets.
3. Use a feature only when each toolchain in CI compiles it. The `AGENTS.md` file of each repository gives the toolchains.
4. Use a C++23 feature only after the build changes to C++23.

### C++20 features to use

- Use `std::bit_cast` to read the bits of a value as a different type. Do not use `memcpy` or a union for this in new code.
- Use the `<bit>` functions, for example `std::popcount`, `std::countl_zero` and `std::rotl`, instead of compiler builtins.
- Use `[[likely]]` and `[[unlikely]]` only when a measurement shows how often the branch runs.
- Use `std::span` for a pointer and a length.
- Use designated initializers for Vulkan structures and other C structures.
- Use `constinit` for global data that must initialize at compile time. Use `consteval` for tables that the compiler must calculate.
- Use concepts to limit template parameters. Do not use `std::enable_if` in new code.
- Use `std::atomic` `wait` and `notify_one` to stop a thread until a value changes. Do not use a sleep loop.
- Use `std::cmp_less` and the other safe comparisons to compare signed and unsigned integers.
- Use `contains` on maps and sets. Use `starts_with` and `ends_with` on strings.
- Use a default three-way comparison (`<=>`) for a type that needs all of the comparison operators.

### C++20 features with limits

- Do not use coroutines on a hot path. A coroutine frame can go on the heap.
- Do not use `std::jthread` for guest threads. Guest threads need a 64 MB stack, and `std::jthread` cannot set the stack size.
- Do not use `std::format` in log calls. The log uses printf-style format strings.
- Do not change the compile options of the recompiled code.

### C++23 features for later

Use these features only after the build changes to C++23:

- `std::expected` for a result that can be an error.
- `std::unreachable` for a code path that cannot occur.
- `std::to_underlying` to get the value of an enumeration.
- `if consteval` and deducing `this`.

Do not use `std::stacktrace`. The C++ library of Apple clang and Zig does not have it.

### Where this code base does not follow cpp-pro

- A pointer that goes through a C API, for example a thread start, can use `new`. The receiver must give the pointer to a `std::unique_ptr` immediately.
- Use `-Wpedantic`, AddressSanitizer and UndefinedBehaviorSanitizer on the runtime and on the tools. Do not use them on the recompiled code. That code reads unaligned and aliased memory on purpose.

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
