# Git Commit Message Guidelines

**⭐ IMPORTANT: All commit messages MUST be in English!**

---

## Quick Reference

### Standard Format

```
<type>(<scope>): <subject>

<body>

<footer>
```

### Type Keywords

| Type | Usage | Example |
|------|-------|---------|
| `feat` | New feature | `feat: add event-driven architecture` |
| `fix` | Bug fix | `fix: resolve LED flashing issue` |
| `docs` | Documentation | `docs: update README` |
| `style` | Code style | `style: format with clang-format` |
| `refactor` | Code refactoring | `refactor: optimize task management` |
| `perf` | Performance | `perf: improve IMU calculation` |
| `test` | Testing | `test: add LCD task tests` |
| `build` | Build system | `build: update CMakeLists` |
| `chore` | Maintenance | `chore: update .gitignore` |

### Rules

✅ **DO**
- Use English only
- Use imperative mood: "add" not "added"
- Start with lowercase
- No period at the end
- Be clear and concise

❌ **DON'T**
- Use Chinese
- Use past tense
- Start with uppercase (in subject)
- Add period at end
- Be vague ("update", "fix bug")

### Quick Examples

```bash
# Feature
git commit -m "feat(led): add constant on mode for level state"

# Bug fix
git commit -m "fix(lcd): resolve display initialization issue"

# Documentation
git commit -m "docs: add event-driven architecture guide"

# Refactoring
git commit -m "refactor(task): remove defaultTask and optimize memory"
```

---

## Common Vocabulary

### Actions
- add - 添加
- fix/resolve - 修复
- update - 更新
- remove/delete - 删除
- refactor - 重构
- optimize - 优化
- implement - 实现
- create - 创建
- improve - 改进
- enhance - 增强

### Technical Terms
- event-driven - 事件驱动
- task - 任务
- blink - 闪烁
- constant on - 常亮
- tilt - 倾斜
- angle - 角度
- sensor - 传感器
- display - 显示
- initialize - 初始化
- priority - 优先级
- memory - 内存
- stack - 堆栈
- heap - 堆

---

## Commit Checklist

Before committing, verify:

- [ ] Message is in English
- [ ] Has correct type (feat/fix/docs/etc.)
- [ ] Subject is clear and concise
- [ ] Uses imperative mood
- [ ] Starts with lowercase
- [ ] No period at end
- [ ] Code is tested locally
- [ ] Compiles without errors

---

**Updated: 2026-01-18**
**Version: 1.1**
