public class TestTarget {
    public static void main(String[] args) throws Exception {
        System.out.println("Test target started. PID: " + ProcessHandle.current().pid());

        // 创建两个线程，模拟 CPU 密集任务
        Thread t1 = new Thread(() -> cpuIntensiveWork("Thread-1"));
        Thread t2 = new Thread(() -> cpuIntensiveWork("Thread-2"));

        t1.start();
        t2.start();

        t1.join();
        t2.join();
    }

    static void cpuIntensiveWork(String name) {
        long count = 0;
        for (int i = 0; i < Integer.MAX_VALUE; i++) {
            // 故意做一些计算
            count += fibonacci(20);
        }
        System.out.println(name + " finished, count=" + count);
    }

    static long fibonacci(int n) {
        if (n <= 1) return n;
        long a = 0, b = 1;
        for (int i = 2; i <= n; i++) {
            long temp = a + b;
            a = b;
            b = temp;
        }
        return b;
    }
}
