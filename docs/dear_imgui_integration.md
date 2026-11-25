# imgui_kit's wheel session and Dear ImGui: notes for a possible integration

By Pascal Thomet, 2026.

----

The wheel session is one part of imgui_kit: `ImGuiKit::SetupWheelSession()`, in `imgui_kit_wheel_session.cpp` (about 160 lines). These notes say how it works, and what it could become inside Dear ImGui. Related: [#9587](https://github.com/ocornut/imgui/pull/9587) (the wheel's owner when a lock starts).

- Set up once, after `ImGui::CreateContext()`, it then runs through context hooks (`ImGui::AddContextHook`). An app adds nothing to its frame.
- It keeps its state per Dear ImGui context, with no static state.
- The touch layer that lived beside it is now [imgui_touch](https://github.com/pthom/imgui_touch), with [its own notes](https://github.com/pthom/imgui_touch/blob/main/docs/dear_imgui_integration.md).

## The wheel session

### What it does

- Without it: a page scrolled with the wheel stops when a plot passes under the mouse, and the plot zooms. On the frame of the arrival, both happen ([#9587](https://github.com/ocornut/imgui/pull/9587) fixes that part).
- With it, as in a browser: a wheel gesture that starts on the page keeps scrolling the page, and the plot sees no wheel. A gesture that starts on the plot zooms the plot.
- A session ends when the mouse moves past the drag threshold, or after Dear ImGui's lock time (`WINDOWS_MOUSE_WHEEL_SCROLL_LOCK_TIMER`).
- Widgets claim the wheel with Dear ImGui's own idiom: `if (ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY)) ...`.

### How

- `NewFramePre`: notes the item that owned the wheel (`GetKeyOwnerData(ImGuiKey_MouseWheelY)->OwnerNext`), since `NewFrame()` gives the wheel back to the window Dear ImGui keeps scrolling.
- `NewFramePost`: when the session is the page's, the page scrolls (or Dear ImGui already scrolled it), and `io.MouseWheel` is set to 0, so that no widget sees it.
- It reads `g.WheelingWindow`, `g.WheelingWindowScrolledFrame`, `g.HoveredWindow`, `g.HoveredIdPreviousFrame`.

### In Dear ImGui

It would not stay an extension: a few lines in `UpdateMouseWheel()`, next to the window lock it extends, behind a setting such as `io.ConfigWindowsWheelSession`.

It does not replace [#9587](https://github.com/ocornut/imgui/pull/9587):
- *#9587* is the minimal fix of a bug: on the frame a wheel lock starts, nobody owns the wheel, so one notch scrolls the window and zooms the item. Two lines, for every app, with no new behavior.
- *The wheel session* goes one step further: the browser's behavior, opt-in. It needs a design discussion (a setting, its name, its default).

## What it copies from Dear ImGui

These rules are copied, not called (they are inside functions of Dear ImGui that do more). At a Dear ImGui bump, each one is checked against its source; the tests named catch a drift in the behaviour.

| Where | What | From (`imgui.cpp`) | Test |
|---|---|---|---|
| `imgui_kit_wheel_session.cpp`, `ScrollByWheel` | the wheel's step: 5 lines of `FontRefSize`, at most 67% of the inner height | `UpdateMouseWheel` | `test_wheel_session.cpp` ("the page scrolls the zooming item under it, and keeps scrolling") |
| `imgui_kit_wheel_session.cpp`, the lock's delay | 0.7 s | `WINDOWS_MOUSE_WHEEL_SCROLL_LOCK_TIMER` | `test_wheel_session.cpp` ("a session ends after a pause") |

## Tests

- 10 unit tests (`tests/test_wheel_session.cpp`), headless, through Dear ImGui's null backend. They queue the events by hand, frame by frame: each one checks one rule. For example: "an item whose ownership comes one frame late keeps the wheel when nothing scrolls (fast frames)".
- One test driven by [Dear ImGui's Test Engine](https://github.com/ocornut/imgui_test_engine) (`tests/test_engine/`), `session_keeps_the_page`: a page scrolled with the wheel keeps scrolling over a zoomable item, which does not zoom; once the session ended, a wheel that starts on the item zooms it. Without `ImGuiKit::SetupWheelSession()`, it fails.
- *The hook order*: the kit is set up before `ImGuiTestEngine_Start()`. The engine draws each test's GUI from its own `NewFramePost` hook, and hooks run in the order they were added: set up after it, the wheel session would see the wheel only after the test's widgets.
