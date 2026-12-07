#!/usr/bin/env python3
"""Differential harness for Recipe LN steps in MagickCore/nt-feature.c (MSVC).

Takes the font-name token test and the AppleRoman membership test of
NTAcquireTypeCache from two revisions, verbatim (the original else-if ladder and
`||` condition where a revision still has them, the name tables and finder where it
has those), compiles each revision's code in a translation unit of its own with
`LocaleCompare` replaced by a recorder, and runs both on every key, case variants,
prefixes, extensions and other font names. Results, assignments to the TypeInfo
members and the logged LocaleCompare call sequences must be equal for every input.

usage (from the repository root, on Windows with the VS 2022 Build Tools):
  python tools/win/nt_feature_token_harness.py BASE CANDIDATE
exit 0 when every input agrees, 1 otherwise.
"""
import os
import subprocess
import sys
import tempfile

VCVARS = (r'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools'
          r'\VC\Auxiliary\Build\vcvars64.bat')
FILE = 'MagickCore/nt-feature.c'
BANNER = '/*\n%%%%'


def show(rev, path):
    return subprocess.run(['git', 'show', '%s:%s' % (rev, path)], check=True,
                          stdout=subprocess.PIPE).stdout.decode('latin-1').replace('\r\n', '\n')


def between(s, a, b, inc_b=False):
    i = s.index(a)
    j = s.index(b, i)
    return s[i:j + (len(b) if inc_b else 0)]


def unit(src, tag):
    """C code defining Token_<tag>() and Member_<tag>() from one revision."""
    defs = ''
    if 'static MagickBooleanType SetTypeInfoToken(' in src:
        start = 'static const char\n  *const TypeStyleNames[]'
        defs = between(src, start, 'static MagickBooleanType SetTypeInfoToken(')
        defs += between(src, 'static MagickBooleanType SetTypeInfoToken(', '\n}\n', True)
        token = '  return(SetTypeInfoToken(type_info,token) == MagickFalse);\n'
    else:
        chain = between(src, '            if (LocaleCompare(token,"Italic") == 0)',
                        '              family_extent=q;\n', True)
        token = ('  char *q=(char *) 1, *family_extent=(char *) 0;\n' + chain +
                 '  return(family_extent == q);\n')
    member = between(src, '        /* Some fonts are known to require special encodings */\n',
                     '          type_info->encoding=ConstantString("AppleRoman");\n', True)
    member = member.replace('type_info->encoding=ConstantString("AppleRoman");', 'return(1);')
    return ('#include "harness.h"\n' + defs +
            '\nint Token_%s(TypeInfo *type_info,const char *token)\n{\n%s}\n' % (tag, token) +
            '\nint Member_%s(TypeInfo *type_info)\n{\n%s  return(0);\n}\n' % (tag, member))


MAIN = r'''#include "harness.h"
#include <stdio.h>
#include <string.h>

char call_log[65536];
size_t calls;

int MockLocaleCompare(const char *a,const char *b)
{
  strcat(call_log,a); strcat(call_log,"|"); strcat(call_log,b); strcat(call_log,";");
  calls++;
  return(_stricmp(a,b));
}

int Token_old(TypeInfo *,const char *);
int Token_new(TypeInfo *,const char *);
int Member_old(TypeInfo *);
int Member_new(TypeInfo *);

static const char *Words[] = {
  "Italic","Oblique","Bold","Thin","ExtraLight","UltraLight","Light","Normal",
  "Regular","Medium","SemiBold","DemiBold","ExtraBold","UltraBold","Heavy","Black",
  "Condensed","Expanded","ExtraCondensed","ExtraExpanded","SemiCondensed",
  "SemiExpanded","UltraCondensed","UltraExpanded",
  "Symbol","Wingdings","Wingdings-2","Wingdings-3",
  "", "Arial", "Ital", "Italics", "Bol", "Bolder", "Wingdings-4", "Wingding",
  "Symbols", "Sym", "Extra", "Light ", " Light", "Semi", "Condense", "Regular2",
  "Times-New-Roman", "Courier", "Segoe-UI", "Black-Italic"
};

static void Variant(const char *w,int v,char *out)
{
  size_t i;
  strcpy(out,w);
  for (i=0; out[i] != '\0'; i++)
    if (v == 1 && out[i] >= 'a' && out[i] <= 'z') out[i]=(char) (out[i]-32);
    else if (v == 2 && out[i] >= 'A' && out[i] <= 'Z') out[i]=(char) (out[i]+32);
    else if (v == 3 && (i % 2) == 0 && out[i] >= 'a' && out[i] <= 'z') out[i]=(char) (out[i]-32);
}

int main(void)
{
  static char log_old[65536];
  size_t w, cases = 0, failures = 0, calls_old;
  int v;
  for (w=0; w < sizeof(Words)/sizeof(*Words); w++)
    for (v=0; v < 4; v++)
    {
      char token[256];
      TypeInfo a, b;
      int ra, rb, ma, mb;
      Variant(Words[w],v,token);
      memset(&a,0,sizeof(a)); memset(&b,0,sizeof(b));
      a.style=b.style=NormalStyle; a.stretch=b.stretch=NormalStretch; a.weight=b.weight=400;
      call_log[0]='\0'; calls=0; ra=Token_old(&a,token); strcpy(log_old,call_log); calls_old=calls;
      call_log[0]='\0'; calls=0; rb=Token_new(&b,token);
      if (ra != rb || a.style != b.style || a.stretch != b.stretch || a.weight != b.weight ||
          strcmp(log_old,call_log) != 0 || calls_old != calls)
        { failures++; printf("TOKEN MISMATCH '%s'\n",token); }
      a.name=token; b.name=token;
      call_log[0]='\0'; calls=0; ma=Member_old(&a); strcpy(log_old,call_log); calls_old=calls;
      call_log[0]='\0'; calls=0; mb=Member_new(&b);
      if (ma != mb || strcmp(log_old,call_log) != 0 || calls_old != calls)
        { failures++; printf("MEMBER MISMATCH '%s'\n",token); }
      cases++;
    }
  printf("%u inputs, %u mismatches (results, assignments and LocaleCompare call sequences)\n",
    (unsigned) cases,(unsigned) failures);
  return(failures != 0);
}
'''


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    base, cand = sys.argv[1], sys.argv[2]
    old, new = show(base, FILE), show(cand, FILE)
    types = show(cand, 'MagickCore/type.h')
    enums = between(types, 'typedef enum\n{\n  UndefinedStretch', '} StyleType;\n', True)
    header = ('#include <stddef.h>\n'
              'typedef enum { MagickFalse = 0, MagickTrue = 1 } MagickBooleanType;\n' + enums +
              'typedef struct _TypeInfo { char *name; StyleType style; StretchType stretch;'
              ' size_t weight; } TypeInfo;\n'
              'int MockLocaleCompare(const char *,const char *);\n'
              '#define LocaleCompare MockLocaleCompare\n')
    work = tempfile.mkdtemp(prefix='nt_token_harness_')
    files = {'harness.h': header, 'old.c': unit(old, 'old'), 'new.c': unit(new, 'new'),
             'main.c': MAIN}
    for name, text in files.items():
        with open(os.path.join(work, name), 'w', encoding='latin-1', newline='') as f:
            f.write(text)
    script = os.path.join(work, 'run.cmd')
    with open(script, 'w') as f:
        f.write('@echo off\ncall "%s" >nul\ncd /d "%%~dp0"\n'
                'cl /nologo /W4 /WX /O2 /D_CRT_SECURE_NO_WARNINGS main.c old.c new.c '
                '/Fe:harness.exe >build.log || exit /b 2\n.\\harness.exe\n' % VCVARS)
    print('base %s, candidate %s, work %s' % (base, cand, work))
    r = subprocess.run([script], cwd=work, shell=True)
    if r.returncode != 0 and os.path.exists(os.path.join(work, 'build.log')):
        print(open(os.path.join(work, 'build.log')).read())
    sys.exit(1 if r.returncode else 0)


if __name__ == '__main__':
    main()
