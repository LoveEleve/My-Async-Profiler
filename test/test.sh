#!/bin/bash

# 测试原版 async-profiler

set -e

cd /data/workspace/my_async_profiler/test

# 编译
echo "=== 编译测试程序 ==="
javac TestTarget.java

# 后台运行
echo "=== 启动测试程序 ==="
java TestTarget > /tmp/test.log 2>&1 &
PID=$!
echo "PID: $PID"

# 等待启动
sleep 2

# 采样
echo "=== 开始采样 (3 秒) ==="
/data/workspace/async-profiler/build/bin/asprof -d 3 -f flamegraph.svg $PID

# 检查结果
echo ""
echo "=== 结果 ==="
if [ -f flamegraph.svg ]; then
    echo "火焰图已生成: flamegraph.svg"
    echo "大小: $(ls -lh flamegraph.svg | awk '{print $5}')"
else
    echo "火焰图生成失败"
fi

# 清理
kill $PID 2>/dev/null || true
