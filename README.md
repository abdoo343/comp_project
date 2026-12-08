<p align="center">
  <a href="#english">English</a> •
  <a href="#arabic">العربية</a>
</p>

---

<a id="english"></a>

# Regex to NFA & E-Closure Calculator (C++)

## Description
A C++ console application simulating core steps of **Lexical Analysis** in **Compiler Construction**. It converts a **Regular Expression** directly into an **NFA** (using Thompson's Construction), prints the transition diagram, and interactively computes the **Epsilon-Closure ($\epsilon$-closure)** for any state.

The implementation relies purely on basic data structures—fixed-size **arrays** for the **Adjacency Matrix** and a manual **Stack** for **Depth-First Search (DFS)**—without STL containers like `vector` or `stack`, keeping the underlying theory clear and easy to trace.

## Features & Supported Operators
* **Concatenation:** e.g., `ab`
* **Alternation (`|`):** e.g., `a|b`
* **Kleene Star (`*`):** e.g., `a*`
* **Grouping (`()`):** e.g., `(a|b)*a`
* **NFA Transition Diagram:** Displays all transitions along with start state `(0)` and accept state `((n))`.
* **Interactive $\epsilon$-closure:** Query multiple states in a single session until entering `-1` to exit.

## Build & Run
Compile the source code using `g++`:

**Linux / macOS:**
```bash
g++ main.cpp -o nfa_eclosure
./nfa_eclosure
```

**Windows:**
```cmd
g++ main.cpp -o nfa_eclosure.exe
nfa_eclosure.exe
```

## Usage
1. Enter a Regular Expression without spaces (e.g., `(a|b)*`).
2. The program builds the NFA and prints the **NDFSA Transition Diagram**.
3. Enter a state number to compute its `e-closure`.
4. Enter `-1` to exit.

### Example
```text
Enter a regular expression: (a|b)*

========= NDFSA Transition Diagram =========
Start State : (0)
Accept State: ((7))
--------------------------------------------
  (0) --[ eps ]--> (1)
  (0) --[ eps ]--> (7)
  (1) --[ eps ]--> (2)
  (1) --[ eps ]--> (4)
  (2) --[ a ]--> (3)
  (3) --[ eps ]--> (6)
  (4) --[ b ]--> (5)
  (5) --[ eps ]--> (6)
  (6) --[ eps ]--> (1)
  (6) --[ eps ]--> (7)
============================================

Enter the state to find its epsilon-closure: 0
e-closure(0) = { 0 1 2 4 7 }
Enter the state to find its epsilon-closure: 3
e-closure(3) = { 1 2 3 4 6 7 }
Enter the state to find its epsilon-closure: -1
Exiting the program.
```

## Technical Notes
* Default maximum capacity is `100` states (configurable via `MAX_STATES`).
* Epsilon transitions are stored internally as `'E'` and displayed as `eps`.

---

<a id="arabic"></a>
<div dir="rtl">

# محول التعبيرات المنتظمة إلى NFA وحاسبة الـ E-Closure (C++)

## الوصف
برنامج مكتوب بلغة C++ يحاكي خطوات أساسية في مرحلة التحليل اللغوي (**Lexical Analysis**) ضمن بناء المترجمات (**Compilers**). يقوم البرنامج بتحويل التعبير المنتظم (**Regular Expression**) مباشرةً إلى مخطط **NFA** (باستخدام خوارزمية Thompson's Construction)، ثم يعرض مخطط الانتقالات، ويتيح حساب مجموعة الـ **Epsilon-Closure ($\epsilon$-closure)** لأي حالة بشكل تفاعلي.

يعتمد البرنامج بالكامل على هياكل البيانات الأساسية مثل المصفوفات الثابتة (**Arrays**) لتمثيل مصفوفة التجاور (**Adjacency Matrix**) والمكدس (**Stack**) في البحث بالعمق (**DFS**)، بدون الاعتماد على مكتبات STL مثل `vector` أو `stack`، مما يسهل تتبع وفهم الآلية النظرية للخوارزمية.

## المميزات والعمليات المدعومة
* **التتابع (Concatenation):** مثل `ab`
* **الاختيار / الاتحاد (`|`):** مثل `a|b`
* **نجمة كلين (`*`):** مثل `a*`
* **التجميع بالأقواس (`()`):** مثل `(a|b)*a`
* **عرض مخطط الـ NFA:** طباعة جميع الانتقالات مع توضيح حالة البداية `(0)` وحالة القبول `((n))`.
* **حساب تفاعلي للـ $\epsilon$-closure:** إمكانية الاستعلام عن أكثر من حالة في نفس الجلسة حتى إدخال `-1` للخروج.

## طريقة التجميع والتشغيل
يمكنك تجميع الكود المصدري باستخدام مترجم `g++`:

**على Linux / macOS:**

<div dir="ltr">

```bash
g++ main.cpp -o nfa_eclosure
./nfa_eclosure
```

</div>

**على Windows:**

<div dir="ltr">

```cmd
g++ main.cpp -o nfa_eclosure.exe
nfa_eclosure.exe
```

</div>

## طريقة الاستخدام
1. أدخل التعبير المنتظم (Regular Expression) بدون مسافات، مثل `(a|b)*`.
2. سيقوم البرنامج ببناء الـ NFA وطباعة مخطط الانتقالات (NDFSA Transition Diagram) تلقائياً.
3. أدخل رقم الحالة التي تريد إيجاد الـ `e-closure` لها (يمكنك تكرار العملية لأكثر من حالة).
4. أدخل `-1` لإنهاء البرنامج.

### مثال توضيحي

<div dir="ltr">

```text
Enter a regular expression: (a|b)*

========= NDFSA Transition Diagram =========
Start State : (0)
Accept State: ((7))
--------------------------------------------
  (0) --[ eps ]--> (1)
  (0) --[ eps ]--> (7)
  (1) --[ eps ]--> (2)
  (1) --[ eps ]--> (4)
  (2) --[ a ]--> (3)
  (3) --[ eps ]--> (6)
  (4) --[ b ]--> (5)
  (5) --[ eps ]--> (6)
  (6) --[ eps ]--> (1)
  (6) --[ eps ]--> (7)
============================================

Enter the state to find its epsilon-closure: 0
e-closure(0) = { 0 1 2 4 7 }
Enter the state to find its epsilon-closure: 3
e-closure(3) = { 1 2 3 4 6 7 }
Enter the state to find its epsilon-closure: -1
Exiting the program.
```

</div>

## ملاحظات تقنية
* الحد الأقصى لعدد الحالات الافتراضي هو `100` حالة (يمكن تعديله عبر الثابت `MAX_STATES`).
* يتم تمثيل انتقالات الإبسلون داخلياً بالحرف `'E'` وتُطبع في المخطط على شكل `eps`.

</div>
