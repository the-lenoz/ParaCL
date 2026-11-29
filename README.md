# Blazingly fast ParaCL implementation

## Key features:
  🚀 Blazingly fast

  🦀 Written in C++
  
  🩼 ParaCL language support
  
  ✊ Written _MANUALLY_

*(Only integer sum parser now supported)*



## Git hook для clang-format

Установите `clang-format` и подключите hook после клонирования репозитория:

```sh
git config core.hooksPath .githooks
```

Перед коммитом hook форматирует все отслеживаемые C/C++-файлы, включая
модули `.cppm` и `.ixx`, и проверяет форматирование содержимого индекса.
Если файлы были изменены форматированием или в индексе есть неформатированный
код, проверьте изменения и добавьте нужные файлы в индекс перед повторным
коммитом. Hook не добавляет файлы в индекс автоматически.
