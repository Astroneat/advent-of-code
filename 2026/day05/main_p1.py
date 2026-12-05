import re

def apply_op(num, op):
    if re.fullmatch(r"\d+", op):
        return num * 10 + int(op)
    if re.fullmatch(r"\*\d+", op):
        return num * int(op[1:])
    if re.fullmatch(r"\/\d+", op):
        return num // int(op[1:])
    if (match := re.fullmatch(r"(\d+)->(\d+)", op)) is not None:
        A = match.group(1)
        B = match.group(2)
        return int(str(num).replace(A, B))
    if re.fullmatch(r"oct", op):
        return int(oct(num)[2:])
    if re.fullmatch(r"bksp", op):
        return num // 10
    
    print(f"Something happened: {num} {op}")
    return -1

def try_all_ops(num, ins, press_cnt):
    if press_cnt == 3:
        return set([num])

    ans = set([num])
    for op in ins:
        new_num = apply_op(num, op)
        ans |= try_all_ops(new_num, ins, press_cnt + 1)
    return ans

def main():
    with open("input.txt", "r", encoding="utf-8") as input:
        content = input.read()
        match = [m.group(1) for m in re.finditer(r"\[([^\]]*)\]", content)]
        all_nums = try_all_ops(0, match, 0)
        print(all_nums)
        print(sum(all_nums))

if __name__ == '__main__':
    main()