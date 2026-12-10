clang++ -std=c++26 main.cpp  -g -O0 -fno-omit-frame-pointer -IInclude \
   -fsanitize=address,undefined \
   -fno-sanitize-recover=all \
   -D_GLIBCXX_DEBUG \
   -Wall -Wextra -Wpedantic -v


./a.out
uv run map.py