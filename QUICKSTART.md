# Быстрый старт - DES CLI

## 🚀 За 5 минут до первого шифрования

### Шаг 1: Установка компилятора (если нет)

**Самый быстрый способ для Windows:**

1. Скачайте MSYS2: https://www.msys2.org/
2. Установите и запустите MSYS2
3. Выполните:
```bash
pacman -Syu
pacman -S mingw-w64-x86_64-gcc
```
4. Добавьте `C:\msys64\mingw64\bin` в PATH

### Шаг 2: Сборка

```cmd
cd C:\proj\schneier\DES.5
build.bat
```

✅ Готово! Файл `des.exe` создан.

### Шаг 3: Первое шифрование

```cmd
echo Hello World! > test.txt
des.exe -e -i test.txt -o test.des -k "mypassword"
des.exe -d -i test.des -o decrypted.txt -k "mypassword"
type decrypted.txt
```

Должны увидеть: `Hello World!`

## 📖 Основные команды

### Шифрование файла
```cmd
des.exe -e -i input.txt -o output.des -k "ваш_ключ"
```

### Расшифрование файла
```cmd
des.exe -d -i output.des -o restored.txt -k "ваш_ключ"
```

### Шифрование через pipe
```cmd
echo Секрет | des.exe -e -k "пароль" > secret.des
```

### Интерактивный ввод ключа
```cmd
des.exe -e -i file.txt -o file.des
```
(Программа сама попросит ввести ключ)

### Текстовый режим (для email)
```cmd
des.exe -e -p -i file.txt -o file.enc -k "ключ"
```

## 🎯 Типичные сценарии

### Защита документа
```cmd
des.exe -e -i document.docx -o document.docx.des -k "секрет"
del document.docx
```

### Восстановление
```cmd
des.exe -d -i document.docx.des -o document.docx -k "секрет"
```

### Шифрование нескольких файлов
```cmd
for %f in (*.txt) do des.exe -e -i "%f" -o "%f.des" -k "общий_ключ"
```

## ❓ Справка

```cmd
des.exe --help
```

## 📚 Подробная документация

- **README.md** - основная документация
- **EXAMPLES.md** - больше примеров
- **INSTALL.md** - проблемы с установкой
- **ARCHITECTURE.md** - как это работает

## ⚠️ Важно помнить

1. **DES устарел** - используйте только для обучения
2. **Сохраняйте ключ** - без него данные не восстановить
3. **Один ключ = одно применение** - не используйте один ключ для всего

## 🆘 Проблемы?

**"где не является внутренней командой"**
→ Установите компилятор (см. INSTALL.md)

**"Wrong key"**
→ Вы ввели неправильный ключ при расшифровании

**"Cannot open file"**
→ Проверьте путь к файлу

## 🎓 Дальше

1. Прочитайте EXAMPLES.md для продвинутых примеров
2. Изучите ARCHITECTURE.md чтобы понять как работает DES
3. Экспериментируйте!

---

**Готово! Теперь вы можете шифровать файлы с DES.** 🔐

Помните: это для обучения, для реальной защиты используйте современные алгоритмы (AES-256).

