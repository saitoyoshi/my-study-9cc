#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "9cc.h"

// 指定されたパスのファイルをすべて読み込んで、文字列（バッファ）として返す関数
static char *read_file(char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp)
        error("cannot open %s: %s", path, strerror(errno));

    // ファイルのサイズを取得
    if (fseek(fp, 0, SEEK_END) != 0)
        error("%s: fseek: %s", path, strerror(errno));
    size_t size = ftell(fp);
    if (fseek(fp, 0, SEEK_SET) != 0)
        error("%s: fseek: %s", path, strerror(errno));

    // ファイル内容を格納するメモリ領域を確保（末尾の '\n' と '\0' 用に +2）
    char *buf = calloc(1, size + 2);
    size_t nr = fread(buf, 1, size, fp);
    if (nr != size)
        error("%s: fread: %s", path, strerror(errno));

    // ファイルの末尾が改行で終わっていない場合、トークナイザが処理しやすいように '\n' を付与
    if (size == 0 || buf[size - 1] != '\n') {
        buf[size] = '\n';
        size++;
    }
    buf[size] = '\0';

    fclose(fp);
    return buf;
}

int main(int argc, char **argv) {
    if (argc != 2)
        error("%s: invalid number of arguments", argv[0]);

    // argv[1] をファイルパスとして受け取り、中身を読み込む
    // char *input = read_file(argv[1]);

    // 読み込んだ文字列をトークナイズへ渡す
    Token *tok = tokenize(argv[1]);
    Function *prog = parse(tok);
    codegen(prog);
    return 0;
}
