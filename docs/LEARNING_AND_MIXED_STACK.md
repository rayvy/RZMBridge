# PySide + C++: how to mix them, and what to read for free

## 1. Can you mix PySide and C++?

Yes. The clean ways are:

1. Python UI, C++ core library, bindings generated with Shiboken.
2. Python UI, C++ worker process, IPC over TCP/JSON.
3. C++ Qt app, Python plugin layer for scripting or extensions.

For this project, the best tradeoff is:

- keep UI thin
- put performance-sensitive code in C++
- keep Blender integration over IPC or a small bridge API

That keeps the system debuggable and avoids mixing UI threads with heavy rendering logic.

## 2. What the code shape should look like

### Option A: Python UI + C++ backend

```text
PySide6 app
  -> calls generated Python module
  -> generated module wraps C++ core
  -> C++ core owns rendering / algorithms / file logic
```

Sketch:

```cpp
// core/scene_engine.hpp
class SceneEngine {
public:
    void addElement(const Element& element);
    void tick(double dt);
};
```

```python
# ui/main_window.py
from sceneengine import SceneEngine

engine = SceneEngine()
engine.tick(0.016)
```

### Option B: Python UI + C++ executable

```text
PySide6 app
  -> TCP/JSON messages
  -> qt_editor_bridge.exe
  -> GPU scene / export / import
```

This is the easiest way to keep Blender and the editor separate.

### Option C: C++ Qt app + Python plugin

```text
Qt/C++ editor
  -> optional Python plugin layer
  -> custom scripts, batch jobs, automation
```

This is good when the C++ app is the real product and Python is only for automation.

## 3. What Qt says officially

Qt for Python states that PySide6 and Shiboken6 are the official Python bindings for Qt, and that Shiboken can expose C++ projects to Python. Qt also explicitly describes several ways to mix Python and C++ in the same Qt ecosystem.

Sources:
- [Qt for Python](https://doc.qt.io/qtforpython-6/)
- [Qt: Python and C++](https://doc.qt.io/qtforpython-6/faq/whatisqt.html)
- [Shiboken docs](https://doc.qt.io/qtforpython-6/shiboken6/index.html)

## 4. Free Russian resources

### C++

- [Список free programming books in Russian](https://github.com/EbookFoundation/free-programming-books/blob/main/books/free-programming-books-ru.md)
- [E-maxx.ru: Сборник алгоритмов с примерами на C++](https://e-maxx.ru/) via the free books list
- [Эффективные алгоритмы и сложность вычислений](https://discopal.ispras.ru/) via the free books list

### Algorithms

- [Курс по алгоритмам и структурам данных, C++](https://github.com/tkhirianov/lections_2020)
- [Free programming books RU list](https://github.com/EbookFoundation/free-programming-books/blob/main/books/free-programming-books-ru.md)

### Vulkan

- [Русский Vulkan Tutorial](https://github.com/faserg1/VulkanTest/blob/master/Tutorial/Readme.md)
- [GitHub translation notes and links](https://github.com/faserg1/VulkanTest/blob/master/Tutorial/Readme.md)

## 5. Reading order I recommend

1. C++ basics and RAII.
2. STL containers, algorithms, smart pointers.
3. Qt signals, slots, object lifetime, event loop.
4. IPC and JSON messaging.
5. Algorithms and data structures.
6. Vulkan only after you already have a working app shell.

## 6. What matters for your goals

- If your goal is a better tool you use every day, the architecture matters more than the graphics API.
- If your goal is portfolio signaling, a C++ core + GPU renderer + clean architecture is more convincing than a pure-Python app.
- If your goal is shipping, do not turn everything into Vulkan immediately.

## 7. Practical advice

Use C++ where it buys you something:

- rendering
- heavy geometry/data processing
- file formats
- hot loops

Keep Python where it is strong:

- automation
- glue code
- quick iteration
- editor scripting

For this project, the lowest-risk split is:

- PySide or Blender Python for glue
- C++ for the bridge app and GPU scene
- sockets/JSON for communication

