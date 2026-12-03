# imgui_kit

Small, standalone additions to [Dear ImGui](https://github.com/ocornut/imgui): rows that fill, groups that align, labels in a column, a few widgets, and a mouse wheel that stays with what it scrolls.

**Try it online:** [the kit's demo](https://pthom.github.io/imgui_kit/). With its code beside it, in C++ or Python: [the interactive explorer](https://pthom.github.io/imgui_explorer/?lib=imguikit).

**Touch screens** moved to their own library: [imgui_touch](https://github.com/pthom/imgui_touch) (the swipe, the long press, the pinch, the phone's keyboard).

*Status: early (0.6). The API may still change.*

## What it is

- Helpers that need nothing but Dear ImGui (1.93 or later, docking or master).
- Organized as Dear ImGui is: one header, `imgui_kit.h`, with its `[SECTION]` index; a few sources (`imgui_kit*.cpp`); the demo in `imgui_kit_demo.cpp` (`ImGuiKit::ShowDemoWindow()`), its sections marked with `IMGUI_DEMO_MARKER`.
- In C++ and in Python: [Dear ImGui Bundle](https://github.com/pthom/imgui_bundle) binds it, and shows its demo in its interactive explorer.

## What it has

- **Em units**: sizes that follow the font (`EmSize()`, `EmToVec2()`), so they stay right on high-DPI screens and when the user zooms the text.
- **Layout**: helpers that measure their parts on the previous frame.
  - A *fill row*: a slider or an input fills the line, and the items after it stay on the right.
  - An *aligned group*: a group placed at the right of the line, or centered.
  - A *column*: a group that knows its width, so that what is inside can be centered under a knob or a slider.
  - A *label column*: labels on the left, and the widgets after them aligned at the widest label.
  - A *flow*: items on a line while they fit, then on the next one, as words in a paragraph.
  - A *group panel*: a frame with a label around a group.
- **Widgets**:
  - A *help marker*: an (i) that shows its text on hover, and on a click or a tap (a touch screen has no hover). Its text can be rendered as Markdown, through a renderer you provide.
  - *Icon buttons*: plus, minus, zoom in, zoom out, 1:1, fit, drawn with the draw list (no icon font needed).
  - A *segmented switch*: exclusive choices in one frame, such as "Demo | Code". Its corners follow the style's `FrameRounding`. Its fill can take a color, e.g. an app's accent color.
  - *Fit text*: a text cut to a width and a number of lines, with an ellipsis.
  - A *resize handle*: a corner that resizes a widget.
- **Wheel session**: the mouse wheel keeps scrolling the window it started on, as in a browser. A page scrolled over a plot keeps scrolling, and the plot zooms only with a wheel that starts on it. One call, after `ImGui::CreateContext()`: `ImGuiKit::SetupWheelSession()`.

Coming later, from [Hello ImGui](https://github.com/pthom/hello_imgui): tweakable themes and their editor.

## Use it

Copy the `imgui_kit*.h` and `imgui_kit*.cpp` files beside Dear ImGui, and compile them with your project. Leave out `imgui_kit_demo.cpp`, or define `IMGUI_KIT_DISABLE_DEMO`, if you do not want the demo. The git tags are the versions (`v0.6.0`); `IMGUI_KIT_VERSION` says which one you have.

Or with CMake:

```cmake
add_subdirectory(imgui_kit)                      # uses your `imgui` target if you have one
target_link_libraries(my_app PRIVATE imgui_kit)
```

Without an `imgui` target, the CMake uses a Dear ImGui package (`find_package(imgui)`: Conan, vcpkg), builds one from `IMGUI_KIT_IMGUI_DIR`, or fetches Dear ImGui (`IMGUI_KIT_FETCH_IMGUI_TAG`).

Installed (`cmake --install`, with `IMGUI_KIT_INSTALL`), the kit is a package: `find_package(imgui_kit)`, then link `imgui_kit::imgui_kit`.

```cpp
#include "imgui_kit.h"

// A slider that fills the line, with an arrow and a help marker on its right
ImGuiKit::BeginFillRow("slice");
ImGui::SliderInt("##slice", &slice, 0, 59);
ImGuiKit::FillRowTail();                        // the items after this call stay on the right
ImGui::ArrowButton("##next", ImGuiDir_Right);
ImGui::SameLine();
ImGuiKit::HelpMarker("Drag the slider, or click the arrow.");
ImGuiKit::EndFillRow();

// Labels on the left, their widgets aligned
ImGuiKit::BeginLabelColumn("audio");
ImGuiKit::Label("Volume");
ImGui::SliderFloat("##volume", &volume, 0.0f, 1.0f);
ImGuiKit::Label("Output");
ImGui::Checkbox("Muted", &muted);
ImGuiKit::EndLabelColumn();

ImGuiKit::ShowDemoWindow();                     // all of it, with its code
```

Define `IMGUI_KIT_USE_STL` for overloads that take `std::string` and `std::vector`.

For AI assistants: [llms.txt](llms.txt): where the API is, how to set the kit up, and its traps.

## In Python

Dear ImGui Bundle includes the kit as `imgui_bundle.imgui_kit`, from its next release (after 1.93.0). Each `begin_x()` / `end_x()` pair is also a context manager named `x`:

```python
from imgui_bundle import imgui, imgui_kit

with imgui_kit.label_column("audio"):
    imgui_kit.label("Volume")
    _, volume = imgui.slider_float("##volume", volume, 0.0, 1.0)
```

The wheel session: `imgui_kit.setup_wheel_session()`, once after `imgui.create_context()`. An app run by Hello ImGui (`hello_imgui.run()`, `immapp.run()`) needs no call.

The [book page](https://imgui-bundle.pages.dev/doc/addons/imgui-kit/) and the [API reference](https://imgui-bundle.pages.dev/doc/api/imgui-kit/imgui-kit/) give the rest.

## Tests

`cmake -B build && cmake --build build && ctest --test-dir build`: the tests run headless, through Dear ImGui's null backend.

The wheel session also has tests driven by [Dear ImGui's Test Engine](https://github.com/ocornut/imgui_test_engine), as a user would drive them: `-DIMGUI_KIT_BUILD_TEST_ENGINE_TESTS=ON` fetches it. Two programs run them:
- `imgui_kit_te_tests`: headless, at full speed (`ctest` runs it). An argument filters the tests by name or group, e.g. `wheel`.
- `imgui_kit_te_tests_visible`: in a window, with the Test Engine's UI, to pick a test and watch it at the chosen speed. `--auto` runs all of them, then exits.

The Test Engine has its own license (free for open source projects: see its `LICENSE.txt`), distinct from the kit's MIT license. It is used for these tests only: the kit does not need it.

Combined with the Test Engine, the kit's setups go before `ImGuiTestEngine_Start()`: the engine draws each test's GUI from its own context hook, which must run after the kit's.

## Proposed upstream

Some helpers start as proposals to Dear ImGui. They live here meanwhile:

- Em units: [ocornut/imgui#6145](https://github.com/ocornut/imgui/pull/6145)
- Aligned groups: [ocornut/imgui#9330](https://github.com/ocornut/imgui/issues/9330)
- Wheel session: related to [ocornut/imgui#9587](https://github.com/ocornut/imgui/pull/9587); how it works inside: [docs/dear_imgui_integration.md](docs/dear_imgui_integration.md)

## License

MIT
