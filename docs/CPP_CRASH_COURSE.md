# C++ Crash Course for This Project

You do not need all of C++ at once. You need the part that lets you build a maintainable Qt app.

## 1. Mental model

C++ is three things at once:

- a compiled language
- a systems language with manual control
- a language with high-level abstractions when used correctly

For this project, the useful rule is:

- own memory with RAII
- keep ownership explicit
- avoid raw `new` in application code unless Qt ownership requires it

## 2. Minimum syntax you need

### Variables

```cpp
int count = 0;
double scale = 1.0;
bool enabled = true;
```

### Functions

```cpp
int add(int a, int b)
{
    return a + b;
}
```

### Classes

```cpp
class Counter
{
public:
    void increment();
    int value() const;

private:
    int m_value = 0;
};
```

### References

Use references when you do not want copies:

```cpp
void printName(const std::string& name);
```

### Const

`const` means the value should not change through that name.

## 3. The parts that matter most

### RAII

Resource Acquisition Is Initialization.

If a class owns a resource, bind cleanup to its destructor.

Example:

```cpp
class FileGuard
{
public:
    explicit FileGuard(const QString& path);
    ~FileGuard();
};
```

### Smart pointers

Use:

- `std::unique_ptr` for unique ownership
- `std::shared_ptr` only when ownership is genuinely shared

Avoid broad `shared_ptr` usage unless you need it.

### STL containers

Useful types:

- `std::vector`
- `std::array`
- `std::string`
- `std::optional`
- `std::variant`
- `std::unordered_map`

## 4. Qt-specific rules

- QObject trees usually own children
- use signals and slots for UI events
- do not block the UI thread
- keep long work in worker threads or separate processes

## 5. What to learn first

Order:

1. variables, functions, classes
2. references, const, pointers
3. RAII and destructors
4. STL containers and algorithms
5. Qt signals/slots
6. CMake
7. threads and async communication
8. Vulkan basics later

## 6. Common mistakes

- confusing pointers and references
- leaking ownership
- mixing UI and heavy logic
- using globals for state that should live in a model
- doing expensive work in event handlers

## 7. Project-specific focus

For `qt_editor_bridge`, you should pay attention to:

- `QString` vs `std::string`
- `QByteArray` for transport payloads
- `QJsonObject` and `QJsonDocument`
- `QObject` lifetime
- `QThread` only when necessary

## 8. Build model

The toolchain flow is:

```text
source -> compiler -> object files -> linker -> executable
```

With CMake, you describe the project once and generate the build system.

## 9. Vulkan direction

If Vulkan is the final renderer path:

- learn instance/device/swapchain basics
- keep rendering behind an interface
- do not spread Vulkan types throughout UI code

## 10. Best practice for you

Your first milestone is not a fancy editor.

Your first milestone is:

- compile
- launch
- accept a socket connection
- parse one JSON message
- show it in the UI

