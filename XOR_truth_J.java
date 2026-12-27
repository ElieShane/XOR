import java.util.Scanner;

public class XOR_truth {
    static String convert(String s, boolean toGray) {
        StringBuilder out = new StringBuilder();
        int prev = 0;
        for (char c : s.toCharArray()) {
            int bit = c - '0', res = prev ^ bit;
            prev = toGray ? bit : res;
            out.append(res);
        }
        return out.toString();
    }

    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        while (true) {
            System.out.println("\n\033[96m== XOR TRUTH CONVERTER ==\033[0m");
            System.out.println(" 1) Binary -> Gray\n 2) Gray -> Binary\n 3) XOR truth table\n 0) Exit");
            System.out.print("\033[93mChoose: \033[0m");
            if (!in.hasNextLine()) break;
            String mode = in.nextLine().trim();
            if (mode.equals("0")) break;
            if (mode.equals("3")) {
                System.out.println(" A B | A^B\n 0 0 |  0\n 0 1 |  1\n 1 0 |  1\n 1 1 |  0");
            } else if (mode.equals("1") || mode.equals("2")) {
                System.out.print("Enter bits: ");
                if (!in.hasNextLine()) break;
                String s = in.nextLine().trim();
                if (!s.matches("[01]+")) System.out.println("\033[91mUse only 0 and 1\033[0m");
                else System.out.println("\033[92mResult: " + convert(s, mode.equals("1")) + "\033[0m");
            } else {
                System.out.println("\033[91mInvalid choice\033[0m");
            }
        }
    }
}
