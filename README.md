<a id="bmstu"></a>
<div align="center">

<img src="docs/images/bmstu-mark.svg" alt="BMSTU portfolio: code and a finite-element mesh" width="88" height="88">

# BMSTU · C++ Engineering Portfolio

**From mesh algorithms and structured data to Qt desktop applications**

Selected coursework at Bauman Moscow State Technical University<br>
STL Algorithms · Computational Geometry · Desktop Development

<p>
  <img src="https://img.shields.io/badge/C%2B%2B17-00599C?style=for-the-badge&amp;logo=cplusplus&amp;logoColor=white" alt="C++17" height="28">
  <img src="https://img.shields.io/badge/Qt_6-27863B?style=for-the-badge&amp;logo=qt&amp;logoColor=white" alt="Qt 6" height="28">
  <img src="https://img.shields.io/badge/STL-374151?style=for-the-badge" alt="Standard Template Library" height="28">
</p>
<p>
  <img src="https://img.shields.io/badge/CMake-064F8C?style=for-the-badge&amp;logo=cmake&amp;logoColor=white" alt="CMake" height="28">
  <img src="https://img.shields.io/badge/MinGW--w64-475569?style=for-the-badge" alt="MinGW-w64" height="28">
  <img src="https://img.shields.io/badge/Qt_Test-27863B?style=for-the-badge&amp;logo=qt&amp;logoColor=white" alt="Qt Test" height="28">
</p>

**English · [Русский](README-ru.md)**

**[Selected work](#selected-work)** · [Skills in code](#skills) · [Quick start](#quick-start)

</div>

---

| **Desktop applications** | **Mesh algorithms** | **Data processing** | **Build & verification** |
|:---:|:---:|:---:|:---:|
| Qt Widgets · XML · Model/View | Topology · Adjacency · Edge midpoints | STL · Binary files · Domain logic | CMake · Qt Test · CTest |

This repository documents my progression through C++ coursework at **Bauman Moscow State Technical University (BMSTU)**. The four projects below show how I design interfaces, manage resources, implement algorithms and turn them into usable programs. Each links directly to the implementation.

<a id="selected-work"></a>
## Selected work

### 01 · Multi-document text editor

**C++17 · Qt Widgets · Strategy pattern · XML · Regular expressions**

A desktop editor with independent document tabs, configurable syntax highlighting, line numbers, dock panels and a coordinated save workflow.

- **Extensible configuration:** the `SyntaxSettingsReader` interface separates the editor from the settings format; the XML implementation supplies language rules without hard-coded C++ keyword lists in the application.
- **Document lifecycle:** `QTextDocument` tracks modifications, `QSaveFile` commits writes, and close/exit dialogs handle saving, cancellation and write errors.
- **Custom rendering:** a line-number gutter follows scrolling and block count; the highlighter carries multi-line comment state between text blocks.

[![Running Qt editor displaying its own syntax-highlighting implementation, document tabs and line numbers](docs/images/text-editor.png)](docs/images/text-editor.png)

*Actual Windows application · `SyntaxHighlighter.cpp` from this repository · captured 13 December 2026. Click to view at full resolution.*

[Project guide](2_course/OOP_Labs/sem2_lab3-4/README.md) · [Window orchestration](2_course/OOP_Labs/sem2_lab3-4/src/MainWindow.cpp) · [Highlighting engine](2_course/OOP_Labs/sem2_lab3-4/src/SyntaxHighlighter.cpp) · [Tests](2_course/OOP_Labs/sem2_lab3-4/tests/EditorTests.cpp)

### 02 · XML data explorer

**C++17 · Qt Model/View · DOM · Ownership · Data provenance**

A tabbed viewer for Moscow catering records: XML documents become hierarchical, two-column trees of organizations, attributes and coordinates.

- **Separated responsibilities:** `MainWindow` handles user actions; `XmlTreeModel`, derived from `QStandardItemModel`, parses and validates data for `QTreeView`.
- **Explicit ownership:** a subtree stays in `std::unique_ptr` until successfully built; moving a document between tabs transfers its items without reading the XML again.
- **Traceable inputs:** four bundled XML samples are generated from an archived CSV copy; a Python preparation script and SHA-256 provenance record make the conversion inspectable. The viewer supports this known schema.

[Project guide](2_course/OOP_Labs/sem2_hw2/README.md) · [Model implementation](2_course/OOP_Labs/sem2_hw2/src/XmlTreeModel.cpp) · [Data provenance](2_course/OOP_Labs/sem2_hw2/data/README.md) · [Tests](2_course/OOP_Labs/sem2_hw2/tests/XmlViewerTests.cpp)

### 03 · Finite-element mesh processing

**C++17 · STL algorithms · Hash tables · Topology · Polymorphic interfaces**

A console tool that loads tetrahedral `.aneu` meshes, queries volume and boundary elements, builds node adjacency and inserts edge midpoints.

- **Format-independent interface:** `MeshLoader` defines the loading contract; `AneuMeshLoader` validates dimensions, node references and input structure.
- **Shared-edge consistency:** normalized edge keys and `std::unordered_map` reuse one midpoint across adjacent volume and boundary elements.
- **Concrete transformation:** the bundled sample goes from **85 to 402 nodes**; tetrahedra grow from **4 to 10 nodes**, boundary triangles from **3 to 6**.

[Mesh operations](2_course/OOP_Labs/sem2_lab1/src/Mesh.cpp) · [Loader](2_course/OOP_Labs/sem2_lab1/src/AneuMeshLoader.cpp) · [Sample mesh](2_course/OOP_Labs/sem2_lab1/MeshExample.aneu)

### 04 · STL data processing and warehouse storage

**Generic algorithms · Stream iterators · Associative containers · Binary I/O**

A console project combining generic numeric processing with a file-backed warehouse: add, replace and remove records, search inventory, check expiry dates and generate reports.

- **Multiple algorithmic approaches:** `vector`, `deque` and `list` share processing through container templates, iterator ranges and STL algorithms; stream iterators support direct file-to-file transformation.
- **Storage boundaries:** `WarehouseStorage` keeps records in `std::map`, appends new binary records and rewrites updates through a temporary file. Loading detects duplicate indexes and incomplete records.
- **Domain logic:** calendar validation accounts for leap years; expiry searches use a common predicate-based search helper, and reports calculate inventory value.

[Project guide](2_course/OOP_Labs/sem2_hw1/README.md) · [Generic processing](2_course/OOP_Labs/sem2_hw1/src/SequentialPart.cpp) · [Storage interface](2_course/OOP_Labs/sem2_hw1/include/Warehouse.h) · [Storage & domain logic](2_course/OOP_Labs/sem2_hw1/src/Warehouse.cpp)

<a id="skills"></a>
## Skills demonstrated in code

| Area | Evidence |
|---|---|
| **C++ abstractions** | Templates, callable predicates, stream operators, abstract interfaces and runtime polymorphism |
| **Memory & resource ownership** | `std::unique_ptr`, Qt parent/child lifetimes, scoped file streams and ownership transfer between models |
| **Algorithms & data structures** | Sequential/associative STL containers, iterator ranges, adjacency sets and hash-based edge deduplication |
| **Desktop architecture** | Signals/slots, Qt Model/View, document state, configurable highlighting and custom widget painting |
| **Files & structured data** | Validated mesh parsing, XML DOM, UTF-8 document I/O and reproducible CSV-to-XML preparation |
| **Build & verification** | CMake, Ninja/MinGW, shared application/test code, Qt Test, CTest and a Windows UI responsiveness check |

<a id="quick-start"></a>
## Quick start

The projects build independently. The quickest entry point is the text editor.

**Prerequisites:** Windows, PowerShell 5.1 or 7, Qt 6.5+ with Widgets, Xml and Test, and a C++17 toolchain. The scripts default to **Qt 6.12.0 MinGW** at `C:\Qt\6.12.0\mingw_64`, with CMake, Ninja and `mingw1310_64` under `C:\Qt\Tools`.

```powershell
git clone https://github.com/GOGSIM/BMSTU.git
cd BMSTU
.\2_course\OOP_Labs\sem2_lab3-4\run.ps1
```

Open `examples/demo.cpp` through **File → Open** to inspect syntax highlighting. Enable line numbers through **View**. The application interface and individual assignment guides are in Russian.

To launch the XML explorer with its four sample files:

```powershell
.\2_course\OOP_Labs\sem2_hw2\run.ps1 -Demo
```

For a different Qt location, pass `-QtRoot 'D:\Qt\6.12.0\mingw_64' -QtTools 'D:\Qt\Tools'`. Save documents and close the editor before rebuilding. The XML launcher closes a previous instance from its own build directory before rebuilding it.

### Verification

Build and run the Qt checks without opening the main application:

```powershell
.\2_course\OOP_Labs\sem2_lab3-4\run.ps1 -Test -BuildOnly
.\2_course\OOP_Labs\sem2_hw2\run.ps1 -Test -BuildOnly
```

Checked locally on **13–14 December 2026**, Windows / Qt 6.12.0 / MinGW GCC 13.1.0:

| Project | Observed result |
|---|---|
| Text editor | Build and CTest passed: `editor_tests` |
| XML explorer | Build and both CTest targets passed: model/UI tests and Windows responsiveness |
| Mesh processing | Build and bundled-sample run passed; midpoint transformation confirmed |
| STL processing & warehouse | CMake build and console-menu smoke check passed |

Checks cover these selected projects; the archive has no single root build or repository-wide CI pipeline. The editor uses regex-based highlighting, and the XML viewer expects its documented schema. These are educational implementations with project-specific scope.

<a id="repository-guide"></a>
## Repository guide

```text
1_course/
  INF_Labs/                 Procedural programming and algorithmic foundations
  OOP_Labs/                 Object-oriented programming foundations
2_course/OOP_Labs/
  sem2_lab1/                Finite-element mesh loader and operations
  sem2_hw1/                 STL processing and binary warehouse storage
  sem2_hw2/                 XML data explorer, samples and tests
  sem2_lab3-4/              Text editor, syntax settings and tests
```

The tree highlights the portfolio entry points. Other labs and homework remain in their course directories.

[↑ Back to top](#bmstu) · [Русская версия](README-ru.md)
