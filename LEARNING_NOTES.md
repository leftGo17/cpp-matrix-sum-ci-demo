# GitHub PR + CI/CD 学习笔记

记录本次从零搭建 `cpp-matrix-sum-ci-demo` 项目，学习 GitHub PR 工作流与 GitHub Actions CI/CD 门禁机制的完整过程。

## 1. 本地项目初始化

```bash
mkdir -p src
# 写 src/matrix_sum.cpp、CMakeLists.txt、.gitignore
mkdir build && cd build
cmake ..
cmake --build .
./matrix_sum
```

- `CMakeLists.txt` 用 `add_executable` 定义可执行文件
- `.gitignore` 排除 `build/`，避免编译产物进入版本控制

## 2. Git 基础操作

```bash
git init
git config user.name / user.email      # 检查身份配置
git add <files>
git commit -m "message"
git log --oneline
```

## 3. 用 gh CLI 创建远程仓库（无需浏览器）

```bash
gh auth status                          # 确认已登录
gh repo create <name> --public --source=. --remote=origin --push
```

一条命令完成：创建 GitHub 仓库 + 关联 `origin` + 推送本地代码。

### 分支改名 master → main

```bash
git branch -M main
git push -u origin main
gh repo edit <owner>/<repo> --default-branch main   # 改 GitHub 默认分支
git push origin --delete master                      # 删除远端旧分支
```

## 4. 分支 + Pull Request 工作流

```bash
git checkout main && git pull origin main
git checkout -b feature/xxx             # 功能分支命名: feature/xxx, fix/xxx
# 改代码、提交
git push -u origin feature/xxx

gh pr create --base main --title "标题" --body "描述"
gh pr view --web                        # 浏览器查看 PR 页面
gh pr checks                            # 命令行查看 CI 检查状态
gh pr checks --watch                    # 持续监控直到检查完成
gh pr view --json mergeable,mergeStateStatus,statusCheckRollup   # 绕开 gh 某些 GraphQL 字段报错
gh pr merge --squash --delete-branch    # squash 合并并删除分支
```

PR 页面关键区域：
- **Conversation**：描述 + 评论
- **Commits**：本次 PR 包含的提交
- **Files changed**：diff 视图，可对具体行加评论（code review）
- 底部合并区域：显示 mergeable 状态、CI 检查结果、Merge 按钮

合并策略三种：`--merge`（保留全部提交）、`--squash`（压缩为一个提交，本次采用）、`--rebase`（变基）。

## 5. GitHub Actions CI 配置

`.github/workflows/ci.yml`：

```yaml
name: CI

on:
  push:
    branches: [ main ]
  pull_request:
    branches: [ main ]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - name: Checkout code
        uses: actions/checkout@v4
      - name: Configure CMake
        run: cmake -B build -S .
      - name: Build
        run: cmake --build build
      - name: Run program
        run: ./build/matrix_sum
      - name: Run unit tests
        run: ctest --test-dir build --output-on-failure
```

- `on:` 定义触发条件（push / pull_request 到 main）
- `jobs.<job_id>.runs-on`：运行环境（GitHub 提供的虚拟机）
- `steps`：顺序执行的操作列表

**踩坑记录**：分支保护规则里配置的 required status check **context 名字**，不是 `gh pr checks` 展示的 `CI/build (pull_request)`，而是 job 的实际 id（本例中是 `build`，因为 job 没有单独设置 `name:` 字段）。可以用下面命令查实际名字：

```bash
gh api repos/<owner>/<repo>/commits/<sha>/check-runs --jq '.check_runs[].name'
```

## 6. 分支保护规则（Branch Protection）—— CI/CD 真正的"门禁"

```bash
# 首次创建保护规则
gh api repos/<owner>/<repo>/branches/main/protection \
  --method PUT \
  --header "Accept: application/vnd.github+json" \
  -F 'required_status_checks[strict]=true' \
  -f 'required_status_checks[contexts][]=build' \
  -F 'enforce_admins=true' \
  -F 'required_pull_request_reviews=null' \
  -F 'restrictions=null'

# 单独修改必需检查的 context 列表
gh api repos/<owner>/<repo>/branches/main/protection/required_status_checks \
  --method PATCH \
  --header "Accept: application/vnd.github+json" \
  -F 'strict=true' \
  -f 'contexts[]=build'

# 查看当前规则
gh api repos/<owner>/<repo>/branches/main/protection/required_status_checks --jq '.contexts'
```

**关键点**：`gh api` 的 `-f` 一律传字符串，`-F` 会把 `true`/`false`/`null`/数字自动转成对应 JSON 类型。布尔值字段（如 `strict`、`enforce_admins`）必须用 `-F`，否则 GitHub API 返回 422（如 `"true" is not a boolean`）。

**效果验证**：
- CI 失败时，PR 页面提示 `Merging is blocked due to failing merge requirements`，Merge 按钮不可点，即使是仓库管理员（`enforce_admins: true`）也无法绕过。
- CI 修复变绿后，提示恢复为 `Merging can be performed automatically`。

## 7. 引入 GoogleTest 单元测试

用 CMake `FetchContent` 自动拉取源码编译，无需系统安装：

```cmake
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(unit_tests tests/test_matrix_ops.cpp)
target_link_libraries(unit_tests PRIVATE gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)
```

本地运行测试：

```bash
ctest --output-on-failure
```

CI 中运行测试：

```bash
ctest --test-dir build --output-on-failure
```

为了让测试代码能独立 include 业务函数，把 `matrixSum`/`matrixMax` 从 `main.cpp` 抽到了 `src/matrix_ops.hpp`（header-only），`main.cpp` 和 `tests/test_matrix_ops.cpp` 都 include 这个头文件。

## 8. 完整闭环总结

```
本地开发 → git init → gh repo create（建仓库+push）
   ↓
建分支 → 改代码 → push → gh pr create（发起 PR）
   ↓
GitHub Actions 自动触发 CI（build + run + ctest）
   ↓
分支保护规则检查 CI 结果 → 决定 Merge 按钮是否可点
   ↓
CI 通过 → gh pr merge --squash --delete-branch（完成合并、清理分支）
```

## 9. 后续可以深入的方向（未展开）

- PR Review 强制审批（`required_pull_request_reviews`）+ 在 Files changed 页面对具体行评论
- CI 多 job 并行（不同编译器/构建类型矩阵）、依赖缓存、失败日志 artifact 上传
- CD：打 tag 触发自动构建发布包
- README 加 CI 状态徽章
