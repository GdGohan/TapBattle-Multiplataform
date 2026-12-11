#!/usr/bin/env python3
"""Regression tests for the Java-to-C translator's corrected AST handling."""
import importlib.util
import tempfile
import unittest
from pathlib import Path

import javalang

ROOT = Path(__file__).resolve().parent.parent
COMPAT_PRESENT = (ROOT / 'PSP/android_psp_compat/include').is_dir()
COMPAT_REASON = ('PSP/android_psp_compat/include ausente neste checkout: sem essa camada o tradutor '
                'nao indexa constantes e APIs Android/GL; o teste nao pode passar aqui')
SPEC = importlib.util.spec_from_file_location("j2c", ROOT / "Tools" / "j2c.py")
j2c = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(j2c)


class J2CRegressionTests(unittest.TestCase):
    def setUp(self):
        j2c.CLS.clear()
        j2c.BYNAME.clear()
        j2c.TODOS.clear()
        j2c.REPORT.clear()
        self.tmp = tempfile.TemporaryDirectory()
        self.src = Path(self.tmp.name) / "Sample.java"
        self.src.write_text(
            """
            enum Mode { ALPHA, BETA }
            class Sample {
                void exercise(int[] values, Mode mode) {
                    String text = "left";
                    text += "right";
                    int[][] grid = {{1, 2}, {3, 4}};
                    for (int value : values) {
                        int negative = -value;
                    }
                switch (mode) {
                        case ALPHA: break;
                        case BETA: break;
                        default: break;
                    }
                }
                void readLine(File file) throws java.io.IOException {
                    try (BufferedReader reader = new BufferedReader(new FileReader(file))) {
                        String line = reader.readLine();
                        if (line != null) return;
                    }
                }
                void catchDoesNotRunOnSuccess() {
                    int value = 0;
                    try { value = 1; }
                    catch (java.io.IOException ex) { value = 2; }
                }
                int parse(String s) { return Integer.parseInt(s); }
                void cleanup() {}
                int parseOr(String s) {
                    int r = 0;
                    try { r = parse(s); return r; }
                    catch (NumberFormatException e) { r = -1; }
                    finally { cleanup(); }
                    return r;
                }
                void fail(String why) { throw new IllegalStateException(why); }
                InputStream openContent(ContentResolver resolver, Uri uri) {
                    return resolver.openInputStream(uri);
                }
            }
            class Outer {
                int outerValue;
                class Inner {
                    int read() { return outerValue; }
                    Outer getOuter() { return Outer.this; }
                }
            }
            class Shape { int area() { return 0; } int twice() { return area() * 2; } }
            class Square extends Shape { int side; int area() { return side * side; } }
            class Clicker {
                int clicks;
                void wire(Handler h, final int bonus) {
                    h.post(new Runnable() { public void run() { clicks += bonus; } });
                    Runnable r = () -> clicks++;
                    r.run();
                }
                int measure(Shape s) { return s.area(); }
            }
            class Voices {
                int[] status = new int[3];
                void playVoice(int i) {}
                class Worker {
                    int idx;
                    void run() {
                        if (Voices.this.status[this.idx] == 1) { Voices.this.playVoice(this.idx); Voices.this.status[this.idx] = 0; }
                    }
                }
            }
            """,
            encoding="utf-8",
        )
        j2c.index_compat(f"{ROOT / 'PSP/android_psp_compat/include'}:{ROOT / 'PORT_C/include'}")
        j2c.index_java(self.tmp.name)

    def tearDown(self):
        self.tmp.cleanup()

    def test_for_each_unary_string_concat_and_multidimensional_array(self):
        info = j2c.CLS["Sample"]
        method = next(m for m in info.node.methods if m.name == "exercise")
        ctx = j2c.Ctx(info)
        for param in method.parameters:
            ctx.declare(param.name, j2c.jt_of_node(param.type))
        c = j2c.stmt(method.body, ctx, 0)
        self.assertIn("for (int32_t j2c_i", c)
        self.assertIn("int32_t value = values[", c)
        self.assertIn("int32_t negative = (-value);", c)
        self.assertIn('J2C_concat(text, "right")', c)
        self.assertIn("J2C_ARRLIT(int32_t *, 2", c)
        self.assertIn("J2C_ARRLIT(int32_t, 2", c)
        self.assertNotIn('J2C_TODO("comando EnhancedForControl"', c)

    def test_enum_switch_labels_are_integer_constants(self):
        info = j2c.CLS["Sample"]
        method = next(m for m in info.node.methods if m.name == "exercise")
        switch = next(node for _, node in method.filter(javalang.tree.SwitchStatement))
        ctx = j2c.Ctx(info)
        ctx.declare("mode", "Mode")
        c = j2c.switch_stmt(switch, ctx, 0)
        self.assertIn("switch (mode)", c)
        self.assertIn("case 0:", c)
        self.assertIn("case 1:", c)
        self.assertNotIn("J2C_TODO", c)

    def test_inner_class_keeps_outer_instance_and_fields(self):
        info = j2c.CLS["Inner"]
        self.assertEqual(info.outer_key, "Outer")
        self.assertTrue(info.inner_nonstatic)
        outdir = Path(self.tmp.name) / "out"
        j2c.gen_class(info, str(outdir))
        header = (outdir / "Inner.h").read_text(encoding="utf-8")
        source = (outdir / "Inner.c").read_text(encoding="utf-8")
        self.assertIn("Outer *j2c_outer;", header)
        self.assertIn("self->j2c_outer->outerValue", source)
        self.assertIn("return self->j2c_outer;", source)

    def test_c_reserved_identifier_is_mangled(self):
        self.assertEqual(j2c.c_ident("auto"), "j2c_auto")
        self.assertEqual(j2c.c_ident("ordinary"), "ordinary")

    def test_supported_api_calls_do_not_count_as_todos(self):
        ctx = j2c.Ctx(j2c.CLS["Sample"])
        ctx.declare("text", "String")
        ctx.declare("items", "List<String>")
        ctx.declare("iter", "Iterator<String>")
        ctx.declare("builder", "StringBuilder")
        cases = {
            'text.equals("x")': "Str_eq(text, \"x\")",
            "text.trim()": "Str_trim(text)",
            "text.getBytes()": "Str_getBytes(text)",
            "text.indexOf('x')": "Str_indexOfC(text, 'x')",
            "text.indexOf('x', 3)": "Str_indexOfCharFrom(text, 'x', 3)",
            'text.indexOf("x", 3)': "Str_indexOfFrom(text, \"x\", 3)",
            "text.lastIndexOf('x', 3)": "Str_lastIndexOfCharFrom(text, 'x', 3)",
            'text.lastIndexOf("x", 3)': "Str_lastIndexOfFrom(text, \"x\", 3)",
            'Integer.parseInt("17")': "J2C_parseIntRadix(",
            "items.size()": "J2CList_size(items)",
            "iter.hasNext()": "J2CIter_hasNext(iter)",
            'builder.append("x")': 'J2CSB_append(builder, "x")',
        }
        for java_expr, c_fragment in cases.items():
            with self.subTest(java_expr=java_expr):
                code, _ = j2c.expr_ct(javalang.parse.parse_expression(java_expr), ctx)
                self.assertIn(c_fragment, code)
        _, bytes_type = j2c.expr_ct(javalang.parse.parse_expression("text.getBytes()"), ctx)
        self.assertEqual("byte[]", bytes_type)
        self.assertEqual([], ctx.todo)
        self.assertEqual({}, dict(j2c.TODOS))

    def test_try_with_resources_declares_reader_and_closes_before_return(self):
        info = j2c.CLS["Sample"]
        method = next(m for m in info.node.methods if m.name == "readLine")
        ctx = j2c.Ctx(info)
        ctx.declare("file", "File")
        self.assertEqual("String", j2c.jt_from_c_ret("const char *"))
        self.assertEqual("int[]", j2c.jt_from_c_ret("int32_t *"))
        ctx.declare("reader", "BufferedReader")
        chained, chained_type = j2c.expr_ct(javalang.parse.parse_expression("reader.readLine().trim()"), ctx)
        self.assertIn("Str_trim(BufferedReader_readLine(reader))", chained)
        self.assertEqual("String", chained_type)
        c = j2c.stmt(method.body, ctx, 0)
        self.assertIn("BufferedReader * reader = BufferedReader_newFileReader(", c)
        self.assertIn("BufferedReader_readLine(reader)", c)
        self.assertLess(c.index("BufferedReader_close(reader);"), c.index("return;"))
        self.assertNotIn('J2C_TODO("metodo de objeto sem tipo", "readLine")', c)

    def test_catch_body_is_not_run_after_normal_try(self):
        info = j2c.CLS["Sample"]
        method = next(m for m in info.node.methods if m.name == "catchDoesNotRunOnSuccess")
        c = j2c.stmt(method.body, j2c.Ctx(info), 0)
        self.assertIn("value = 1", c)
        self.assertNotIn("value = 2", c)
        # Nada no corpo lanca no runtime C: o catch e inalcancavel e sai sem setjmp nem TODO.
        self.assertIn("catch inalcancavel", c)
        self.assertNotIn("setjmp", c)
        self.assertNotIn("J2C_TODO", c)

    def test_rodada11_real_try_catch_finally(self):
        info = j2c.CLS["Sample"]
        j2c.analyze_throws()
        self.assertIn("parse", j2c.MAY_THROW)          # o metodo deixa escapar NumberFormatException? nao: captura
        method = next(m for m in info.node.methods if m.name == "parseOr")
        ctx = j2c.Ctx(info)
        ctx.return_type = "int"
        for param in method.parameters:
            ctx.declare(param.name, j2c.jt_of_node(param.type))
        ctx.volatile_locals = j2c.has_real_try(method.body)
        self.assertTrue(ctx.volatile_locals)
        c = j2c.stmt(method.body, ctx, 0)
        self.assertIn("setjmp(", c)
        self.assertIn("J2C_EX_NumberFormatException", c)
        self.assertIn("Sample_parse(self, s)", c)
        self.assertIn("J2C_ex_pop(&", c)
        # o finally roda antes do return de dentro do try
        self.assertLess(c.index("Sample_cleanup(self)"), c.index("return j2c_return_"))
        self.assertIn("int32_t volatile r", c)
        self.assertNotIn("J2C_TODO", c)
        thrower = next(m for m in info.node.methods if m.name == "fail")
        c2 = j2c.stmt(thrower.body, j2c.Ctx(info), 0)
        self.assertIn("J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalStateException", c2)

    def test_content_resolver_input_stream_uses_psp_adapter(self):
        info = j2c.CLS["Sample"]
        method = next(m for m in info.node.methods if m.name == "openContent")
        ctx = j2c.Ctx(info)
        ctx.declare("resolver", "ContentResolver")
        ctx.declare("uri", "Uri")
        c = j2c.stmt(method.body, ctx, 0)
        self.assertIn("ContentResolver_openInputStreamJava(resolver, uri)", c)

    @unittest.skipUnless(COMPAT_PRESENT, COMPAT_REASON)
    def test_rodada6_paren_unary_char_literals_and_strings(self):
        """Bugs achados rodando o jogo (rodada 6)."""
        ctx = j2c.Ctx(j2c.CLS["Sample"])
        ctx.declare("y", "int")
        ctx.declare("h", "int")
        ctx.declare("i", "int")
        ctx.declare("flag", "int")
        ctx.declare("data", "byte[]")
        ctx.declare("items", "List<String>")
        ctx.declare("gl", "GL10")
        cases = {
            # javalang perdia o unario dentro de parenteses: (short)(-y) virava (short)(y)
            "(short)(-y)": "(-y)",
            "(short)(-(y + h))": "(-(y + h))",
            "(i++)": "(i++)",
            # char nao-ASCII: em C 'ꀀ' e uma constante multi-caractere com valor errado
            "flag & '\\ua000'": "0xa000",
            # literal com seletor: "x".getBytes()
            '"gdgohan".getBytes()': 'Str_getBytes("gdgohan")',
            # List.toArray devolvia a propria lista
            "items.toArray(new String[0])": "J2CList_toArray(items)",
            # new String(bytes[, charset])
            "new String(data)": "Str_fromBytes(data)",
            'new String(data, "Shift_JIS")': 'J2C_strFromBytesCS(data, 0, 0x7FFFFFFF, "Shift_JIS")',
            # GL10.glX -> funcao GL global da camada PSP
            "gl.glBlendFunc(GL10.GL_SRC_ALPHA, GL10.GL_ONE_MINUS_SRC_ALPHA)": "glBlendFunc(770, 771)",
        }
        for java_expr, c_fragment in cases.items():
            with self.subTest(java_expr=java_expr):
                code, _ = j2c.expr_ct(javalang.parse.parse_expression(java_expr), ctx)
                self.assertIn(c_fragment, code)
                self.assertNotIn("J2C_TODO", code)

    def test_rodada11_qualified_outer_this_keeps_selectors(self):
        """SoundEffect.this.audio_status[i] == 1 virava self->j2c_outer == 1 (vozes mudas)."""
        info = j2c.CLS["Worker"]
        method = next(m for m in info.node.methods if m.name == "run")
        c = j2c.stmt(method.body, j2c.Ctx(info), 0)
        self.assertIn("self->j2c_outer->status[self->idx] == 1", c)
        self.assertIn("Voices_playVoice(self->j2c_outer, self->idx)", c)
        self.assertIn("(self->j2c_outer->status[self->idx] = 0)", c)
        self.assertNotIn("self->j2c_outer;", c)

    @unittest.skipUnless(COMPAT_PRESENT, COMPAT_REASON)
    def test_rodada11_constants_new_selectors_and_numeric_promotion(self):
        ctx = j2c.Ctx(j2c.CLS["Sample"])
        ctx.declare("dir", "File")
        ctx.declare("name", "String")
        ctx.declare("x", "double")
        ctx.declare("y", "double")
        ctx.declare("ch", "int")
        ctx.declare("gl", "GL10")
        ctx.declare("tex", "int[]")
        ctx.declare("fos", "FileOutputStream")
        ctx.declare("data", "byte[]")
        cases = {
            # new X(...).metodo(): o .exists() era descartado (ball.png nunca era copiado)
            "!new File(dir, name).exists()": "File_exists(File_new2(dir, name))",
            # constantes de java.lang e android.* indexadas dos headers
            "Integer.MAX_VALUE": "Integer_MAX_VALUE",
            "AudioFormat.CHANNEL_OUT_MONO": "AudioFormat_CHANNEL_OUT_MONO",
            "Paint.Style.STROKE": "Paint_Style_STROKE",
            # nome totalmente qualificado
            "android.view.KeyEvent.KEYCODE_BUTTON_A": "KeyEvent_KEYCODE_BUTTON_A",
            # conta em ponto flutuante nao vira divisao inteira por intptr_t
            "(int)(Math.atan2(y, x) * 180.0 / Math.PI) + 90": "(atan2(y, x) * 180.0) / Math_PI",
            # sobrecarga herdada + receptor convertido para a classe-base
            "fos.write(data)": "OutputStream_writeArray(((OutputStream *)(fos)), data)",
            # convencao (array, offset) das APIs GL do Java
            "gl.glGenTextures(1, tex, 0)": "glGenTextures(1, ((GLuint *)(tex) + (0)))",
        }
        for java_expr, c_fragment in cases.items():
            with self.subTest(java_expr=java_expr):
                code, _ = j2c.expr_ct(javalang.parse.parse_expression(java_expr), ctx)
                self.assertIn(c_fragment, code)
                self.assertNotIn("J2C_TODO", code)
                self.assertNotIn("intptr_t)(3.14", code)
        _, t = j2c.expr_ct(javalang.parse.parse_expression("ch * 0.5"), ctx)
        self.assertEqual("double", t)

    def test_rodada11_anonymous_classes_lambdas_and_virtual_dispatch(self):
        j2c.compute_overrides()
        anon = [k for k in j2c.CLS if k.startswith("Clicker_anon")]
        lam = [k for k in j2c.CLS if k.startswith("Clicker_lambda")]
        self.assertEqual(1, len(anon))
        self.assertEqual(1, len(lam))
        info = j2c.CLS[anon[0]]
        self.assertEqual([("bonus", "int")], info.captures)          # local capturado vira campo
        self.assertTrue(info.inner_nonstatic)
        outdir = Path(self.tmp.name) / "out"
        j2c.gen_class(info, str(outdir))
        src = (outdir / f"{anon[0]}.c").read_text(encoding="utf-8")
        self.assertIn("self->j2c_outer->clicks += self->bonus", src.replace("(", "").replace(")", ""))
        clicker = j2c.CLS["Clicker"]
        wire = next(m for m in clicker.node.methods if m.name == "wire")
        ctx = j2c.Ctx(clicker)
        for q in wire.parameters:
            ctx.declare(q.name, j2c.jt_of_node(q.type))
        c = j2c.stmt(wire.body, ctx, 0)
        self.assertIn(f"{anon[0]}_new(self, bonus)", c)              # outer + captura
        self.assertIn(f"{lam[0]}_new(self)", c)
        self.assertIn("j2c_virt_run_0((void *)(r))", c)              # chamada pela interface
        self.assertNotIn("classe anonima", c)
        # despacho virtual: Shape.area() sobrescrito em Square
        self.assertIn(("Shape", "area", 0), j2c.OVERRIDDEN)
        measure = next(m for m in clicker.node.methods if m.name == "measure")
        ctx2 = j2c.Ctx(clicker)
        ctx2.declare("s", "Shape")
        self.assertIn("j2c_virt_area_0((void *)(s))", j2c.stmt(measure.body, ctx2, 0))
        hdr, dsrc = j2c.gen_dispatch()
        body = "\n".join(dsrc)
        self.assertIn("case Square_CLSID: return", body)
        self.assertIn("case Shape_CLSID: return", body)

    @unittest.skipUnless(COMPAT_PRESENT, COMPAT_REASON)
    def test_rodada11_compat_dir_list_accepts_windows_paths(self):
        before = len(j2c.EXT)
        j2c.index_compat(f"{ROOT / 'PSP/android_psp_compat/include'};{ROOT / 'PORT_C/include'}")
        self.assertGreaterEqual(len(j2c.EXT), before)
        self.assertIn("Math_PI", j2c.EXT_CONSTS)
        self.assertEqual(j2c.EXT_CONST_ALIAS.get(("o", "a")), ("ext_o_a", "boolean"))

    def test_dump_manifest_writes_newline_as_char_not_string_pointer(self):
        sources = (
            ROOT / "PORT_C/DumpCompleteness.c",
            ROOT / "Tools/overrides/DumpCompleteness.c/functions/DumpCompleteness_writeManifest.c",
        )
        for path in sources:
            with self.subTest(path=path):
                code = path.read_text(encoding="utf-8")
                self.assertIn("BufferedWriter_writeChar(w, '\\n');", code)
                self.assertNotIn("BufferedWriter_write(w, '\\n');", code)

    def test_game_data_file_to_bytes_does_not_close_wrapped_stream_twice(self):
        java = (ROOT.parent / "java/GameData.java").read_text(encoding="utf-8")
        c = (ROOT / "PORT_C/GameData.c").read_text(encoding="utf-8")
        java_method = java[java.index("public static byte[] fileToBytes"):java.index("public static String detectOBJorMTL")]
        c_method = c[c.index("int8_t * GameData_fileToBytes"):c.index("const char * GameData_detectOBJorMTL")]
        self.assertIn("dis.close();", java_method)
        self.assertNotIn("fis.close();", java_method)
        self.assertIn("DataInputStream_close(dis);", c_method)
        self.assertNotIn("FileInputStream_close(fis);", c_method)


if __name__ == "__main__":
    unittest.main()
