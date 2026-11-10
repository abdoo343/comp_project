# E-Closure Calculator (C++)

## الوصف (Description)
برنامج مبسط مكتوب بلغة C++ لحساب الـ Epsilon-Closure (e-closure) الخاص بمرحلة التحليل اللغوي (Lexical Analysis) في بناء المترجمات (Compilers). 

يعتمد البرنامج بالكامل على هياكل البيانات الأساسية مثل المصفوفات العادية (Arrays) لمحاكاة الـ (Adjacency Matrix) والمكدس (Stack)، وذلك بدون الاعتماد على مكتبات معقدة مثل `vector`، مما يسهل فهم الآلية النظرية لانتقالات الحالات.

## طريقة التجميع والتشغيل (Build & Run)
يمكنك تجميع الكود المصدري باستخدام مترجم `g++` من خلال سطر الأوامر:

```bash
g++ main.cpp -o eclosure.exe
```

ثم قم بتشغيل الملف التنفيذي الناتج:

```cmd
eclosure.exe
```

## طريقة الاستخدام (Usage)
عند تشغيل البرنامج، اتبع التعليمات على الشاشة لإدخال مخطط الـ NFA:
1. أدخل عدد الحالات الكلي.
2. أدخل عدد انتقالات الإبسلون ($\epsilon$).
3. أدخل مسارات الانتقال (رقم حالة البداية ثم مسافة ثم رقم حالة النهاية).
4. أخيراً، أدخل رقم الحالة التي تريد إيجاد مجموعة الـ e-closure لها.

### مثال توضيحي (Example)

**شاشة الإدخال (Input):**
```text
Enter number of states: 4
Enter number of epsilon transitions: 3
Enter the transitions (from_state to_state) - states from 0 to 3:
0 1
0 2
1 3
Enter the state to find its epsilon-closure: 0
```

**الإخراج (Output):**
```text
e-closure(0) = { 0 1 2 3 }
```
