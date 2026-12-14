import re

key, value = input().split(":", 1)
# fullmatch 要求整个值字段都是带可选符号的整数，空白只允许在两端。
match = re.fullmatch(r"\s*([+-]?[0-9]+)\s*", value)
if match:
    print(key.strip(), int(match[1]))
