import re
import numpy as np

def find_def(defs, target):
    target_line = re.search(fr"^{target}\b.*", defs, re.MULTILINE)
    if target_line is None:
        return f"[error] Target not found: {target}"
    
    if (match_type1 := re.fullmatch(fr"{target} is at (\d+),(\d+)", target_line.group(0))) is not None:
        return (int(match_type1.group(1)), int(match_type1.group(2)))
    
    if (match_type2 := re.fullmatch(fr"{target} is ([-|+]?\d+),([-|+]?\d+) from (\w+)", target_line.group(0))) is not None:
        X = match_type2.group(3)
        pos_X = find_def(defs, X)
        offset = (int(match_type2.group(1)), int(match_type2.group(2)))
        return tuple((np.array(pos_X) + np.array(offset)).tolist())
    
    if (match_type3 := re.fullmatch(fr"{target} is between (\w+) and (\w+)", target_line.group(0))) is not None:
        X = match_type3.group(1)
        Y = match_type3.group(2)
        pos_X = find_def(defs, X)
        pos_Y = find_def(defs, Y)
        return tuple(((np.array(pos_X) + np.array(pos_Y)) // 2).tolist())
    
    print(f"[error] Cannot find target in definitions: {target}")

def main():
    with open("input.txt", "r") as input:
        content = input.read()
        # print(content)
        print(find_def(content, "SHOVEL"))


if __name__ == '__main__':
    main()