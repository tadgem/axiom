# Automation Strengthening Tasks

_Companion to `meta/tasks.md`._

Goal: make code that drifts from the established conventions and quality patterns fail to compile locally or fail required CI checks.

## 1. Compiler-Level Gates

- [ ] Keep `-Werror` and `COMPILE_WARNING_AS_ERROR` applied to all Axiom project targets.
- [ ] Continue suppressing warnings only for vendored/third-party source files and system include paths.
- [ ] Add a stricter warning baseline after cleaning existing violations:
  - [ ] `-Wshadow`
  - [ ] `-Wnon-virtual-dtor`
  - [ ] `-Woverloaded-virtual`
  - [ ] `-Wcast-align`
  - [ ] `-Wnull-dereference`
  - [ ] `-Wdouble-promotion`
  - [ ] `-Wimplicit-fallthrough`
  - [ ] `-Wformat=2`
  - [ ] `-Wconversion` / `-Wsign-conversion` once existing noise is resolved
  - [ ] GCC: `-Werror=unused-result`
- [ ] Set `CMAKE_CXX_STANDARD_REQUIRED ON`.
- [ ] Set `CMAKE_CXX_EXTENSIONS OFF`.
- [ ] Add CI builds using both GCC and Clang to catch compiler-specific diagnostics.

## 2. Make Old Patterns Fail Compilation

- [ ] Keep removed logging names absent (`VKU_LOG_ERR`, `AXM_LOG(`, `vku_internal_printf`) so reintroductions fail naturally.
- [ ] Use `[[deprecated("...")]]` plus `-Werror=deprecated-declarations` for transitional APIs before deleting them entirely.
- [ ] Make GPU resource wrappers move-only with deleted copy constructors and assignments.
- [ ] Add `static_assert(!std::is_copy_constructible_v<...>)` checks for move-only resources.
- [ ] Prefer `std::span` and `std::string_view` as the only public overloads where raw pointer/length or `const char*` is unnecessary.
- [ ] Consider `#pragma GCC poison` for removed macro/function identifiers where deletion alone is insufficient.

## 3. Blocking Formatting and Convention Checks

- [ ] Create `cmake/CheckConventions.cmake` to scan project-owned code for banned patterns.
- [ ] Add a `check-conventions` CMake custom target.
- [ ] Make `check-format` and `check-conventions` build prerequisites, for example:
  - [ ] `add_dependencies(axiom check-format check-conventions)`
- [ ] Ban project-owned occurrences of:
  - [ ] removed logging names/macros,
  - [ ] empty destructor definitions (`virtual ~Type() {}`),
  - [ ] direct `std::cout` / `std::cerr` outside the logging facade,
  - [ ] raw `new` / `delete` outside allocator code,
  - [ ] duplicate CMake configuration lines,
  - [ ] manual source lists instead of `GLOB_RECURSE ... CONFIGURE_DEPENDS`,
  - [ ] forbidden public-header includes such as `vku/vku.h` where an internal include is required.
- [ ] Run the same convention check in CI.

## 4. Clang-Tidy Integration

- [ ] Add `AXIOM_ENABLE_CLANG_TIDY` CMake option.
- [ ] Wire `CMAKE_CXX_CLANG_TIDY` with `--warnings-as-errors=*` when enabled.
- [ ] Restrict clang-tidy to project-owned files using include/header filters.
- [ ] Add clang-tidy checks aligned with project conventions:
  - [ ] `modernize-use-nodiscard`
  - [ ] `modernize-use-equals-default`
  - [ ] `modernize-use-override`
  - [ ] `modernize-use-default-member-init`
  - [ ] `cppcoreguidelines-special-member-functions`
  - [ ] `performance-unnecessary-value-param`
  - [ ] `readability-avoid-const-params-in-decls`
  - [ ] `readability-identifier-naming`
  - [ ] `misc-include-cleaner`
  - [ ] `google-explicit-constructor`
  - [ ] `bugprone-*` checks
- [ ] Evaluate a custom clang-tidy plugin if AST-level enforcement is needed for:
  - [ ] required `const`/nodiscard query methods,
  - [ ] move-only resource handle rules,
  - [ ] public API not exposing raw Vulkan types,
  - [ ] read-only string parameters using `std::string_view`.

## 5. Negative Compile Tests

- [ ] Add CTest or `try_compile` tests that expect compilation to fail when:
  - [ ] `VKU_LOG_ERR` or `AXM_LOG` is used,
  - [ ] a move-only GPU resource is copied,
  - [ ] a `[[nodiscard]]` / `NO_DISCARD` result is ignored under `-Werror`,
  - [ ] raw pointer + length is passed where `std::span` is required,
  - [ ] public headers are included without intended dependencies.

## 6. CI, Presets, and Merge Protection

- [ ] Configure CI with `CMAKE_COMPILE_WARNING_AS_ERROR=ON`.
- [ ] Configure a CI preset with `AXIOM_ENABLE_CLANG_TIDY=ON`.
- [ ] Run `check-format` and `check-conventions` as required CI steps.
- [ ] Keep the validation-layer smoke test as a required CI step.
- [ ] Add `CMakePresets.json` with shared `dev` and `ci` presets for warnings, clang-tidy, and sanitizers.
- [ ] Enable GitHub branch protection requiring all CI checks before merge.
- [ ] Optionally add a pre-commit hook for formatting and convention checks.
