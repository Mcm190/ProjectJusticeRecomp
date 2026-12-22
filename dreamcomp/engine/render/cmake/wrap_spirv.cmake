# Wraps glslc's -mfmt=c output (a bare brace-enclosed list of words) in a C++ declaration, so the
# generated header can simply be included. Invoked with -DIN= -DOUT= -DSYM=.
file(READ ${IN} _words)
if(NOT _words MATCHES "{")  # glslangValidator -x: the list without its braces
  set(_words "{\n${_words}}")
endif()
file(WRITE ${OUT}
     "// Generated from a GLSL shader by glslc. Do not edit.\n"
     "#pragma once\n#include <cstdint>\n"
     "static const std::uint32_t ${SYM}[] = ${_words};\n")
