#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        fprintf(stderr, "usage: embed OUT.c FILES...\n");
        return 1;
    }

    FILE* out = fopen(argv[1], "w");
    if (!out)
    {
        perror(argv[1]);
        return 1;
    }

    fputs("#include <stddef.h>\n", out);
    for (int i = 2; i < argc; i++)
    {
        FILE* in = fopen(argv[i], "rb");
        if (!in)
        {
            perror(argv[i]);
            return 1;
        }

        fprintf(out, "static const unsigned char f%d[] = {", i);
        int c;
        size_t n = 0;
        while ((c = fgetc(in)) != EOF)
        {
            fprintf(out, "%s%d,", n % 24 ? "" : "\n", c);
            n++;
        }

        fputs("0};\n", out);
        fclose(in);
    }

    fputs(
        "typedef struct { const char* name; const unsigned char* data; size_t "
        "len; } EmbeddedFile;\nconst EmbeddedFile embedded_files[] = {\n",
        out);

    for (int i = 2; i < argc; i++)
    {
        const char* base = strrchr(argv[i], '/');
        base = base ? base + 1 : argv[i];
        size_t len = strlen(base);
        if (len > 4 && !strcmp(base + len - 4, ".lua"))
        {
            len -= 4;
        }

        fprintf(out, "    { \"%.*s\", f%d, sizeof f%d - 1 },\n", (int)len, base,
                i, i);
    }

    fprintf(out, "};\nconst size_t embedded_count = %d;\n", argc - 2);
    if (fclose(out) != 0)
    {
        perror(argv[1]);
        return 1;
    }

    return 0;
}
