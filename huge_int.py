import sys
if hasattr(sys, "set_int_max_str_digits"):
    sys.set_int_max_str_digits(0)

input = sys.stdin.readline
#sys.stdout.write(str(res))


def pow_mod(a, b, mod):
    res = 1
    bits = bin(b)[2:][::-1]
    for bit in bits:
        if (bit == '1'):
            res *= a
            res %= mod
        a *= a
        a %= mod
    return res

a = int(input())
b = int(input())
res = pow_mod(a, b, 10)
sys.stdout.write(str(res))

# O TakTik 2.0


