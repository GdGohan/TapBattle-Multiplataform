package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.BitmapFactory;
import android.util.Log;

import java.io.*;
import java.nio.*;
import java.util.*;

import javax.microedition.khronos.opengles.GL10;

/**
 * Loader OBJ + MTL (suporte a múltiplos materiais -> SubMesh)
 * Compatível com OpenGL ES 1.x.
 *
 * Observações:
 * - Espera texturas em PNG (o código troca ".dds" -> ".png" automaticamente).
 * - Usa abordagem "explodida": cada face tem seus vértices duplicados (mais simples).
 * - Para modelos grandes prefira índices reais e normalização por vértice pré-calculada.
 */
public class AndroidGLModel {

    private static final String TAG = "AndroidGLModel";

    private final Context context;
    private final List<SubMesh> subMeshes = new ArrayList<>();
    private Map<String, AndroidGLTexture> materialTextures = new HashMap<>();

    // ---------- Construtores ----------
    // Constrói fornecendo InputStream do OBJ; tentará ler mtllib do próprio OBJ
    public AndroidGLModel(InputStream objStream) throws Exception {
        this.context = Utility.activ;
        loadOBJ(objStream);
    }

    // Constrói fornecendo mapa de texturas (útil se já tiver carregado o MTL externamente)
    public AndroidGLModel(InputStream objStream, Map<String, AndroidGLTexture> textures) throws Exception {
        this.context = Utility.activ;
        if (textures != null) this.materialTextures = textures;
        loadOBJ(objStream);
    }

    // ---------- Loader OBJ ----------
    private void loadOBJ(InputStream input) throws Exception {
        BufferedReader reader = new BufferedReader(new InputStreamReader(input));

        List<float[]> vList = new ArrayList<>();
        List<float[]> vtList = new ArrayList<>();

        SubMesh currentMesh = new SubMesh();
        // currentMesh.texture = null; // já é null por padrão

        // buffers temporários para a submesh atual
        List<Float> vertices = new ArrayList<>();
        List<Float> texCoords = new ArrayList<>();
        List<Short> indices = new ArrayList<>();

        String line;
        int indexCounter = 0;

        while ((line = reader.readLine()) != null) {
            line = line.trim();
            if (line.isEmpty() || line.startsWith("#")) continue;

            if (line.startsWith("v ")) {
                String[] p = line.split("\\s+");
                if (p.length >= 4) {
                    vList.add(new float[]{
                            Float.parseFloat(p[1]),
                            Float.parseFloat(p[2]),
                            Float.parseFloat(p[3])
                    });
                }

            } else if (line.startsWith("vt ")) {
                String[] p = line.split("\\s+");
                if (p.length >= 3) {
                    vtList.add(new float[]{
                            Float.parseFloat(p[1]),
                            1.0f - Float.parseFloat(p[2]) // inverter V
                    });
                }

            } else if (line.startsWith("mtllib ")) {
                // tenta carregar o MTL relativo (se possível)
                String mtlName = line.substring(7).trim();
                try {
                    InputStream mtlStream = new FileInputStream(AndroidData.getFile(context, mtlName));
                    Map<String, AndroidGLTexture> m = MTLParser.loadMTL(context, mtlStream);
                    // mescla sem sobrescrever entradas já passadas externamente
                    for (Map.Entry<String, AndroidGLTexture> e : m.entrySet()) {
                        if (!materialTextures.containsKey(e.getKey())) {
                            materialTextures.put(e.getKey(), e.getValue());
                        }
                    }
                } catch (Exception e) {
                    Log.w(TAG, "mtllib load falhou: " + mtlName + " -> " + e);
                }

            } else if (line.startsWith("usemtl ")) {
                // se já temos dados acumulados, grava a submesh atual e inicia uma nova
                if (!vertices.isEmpty()) {
                    buildSubMesh(currentMesh, vertices, texCoords, indices);
                    subMeshes.add(currentMesh);

                    vertices.clear();
                    texCoords.clear();
                    indices.clear();
                    indexCounter = 0;
                    currentMesh = new SubMesh();
                }
                String currentMaterial = line.substring(7).trim();
                currentMesh.texture = materialTextures.get(currentMaterial);

            } else if (line.startsWith("f ")) {
                String[] p = line.split("\\s+");
                // suporte apenas a faces triangulares; se forem quads, idealmente deve triangulá-las
                if (p.length < 4) continue;
                // assume triangulado: f v1/vt1 v2/vt2 v3/vt3
                for (int i = 1; i <= 3; i++) {
                    String[] idx = p[i].split("/");

                    int vIndex = Integer.parseInt(idx[0]) - 1;
                    int tIndex = (idx.length > 1 && !idx[1].isEmpty()) ? Integer.parseInt(idx[1]) - 1 : -1;

                    float[] v = vList.get(vIndex);
                    vertices.add(v[0]);
                    vertices.add(v[1]);
                    vertices.add(v[2]);

                    if (tIndex >= 0 && tIndex < vtList.size()) {
                        float[] uv = vtList.get(tIndex);
                        texCoords.add(uv[0]);
                        texCoords.add(uv[1]);
                    } else {
                        texCoords.add(0f);
                        texCoords.add(0f);
                    }

                    indices.add((short) indexCounter);
                    indexCounter++;
                }
            }
        }

        // adiciona última submesh acumulada (se existir)
        if (!vertices.isEmpty() || currentMesh.texture != null) {
            buildSubMesh(currentMesh, vertices, texCoords, indices);
            subMeshes.add(currentMesh);
        }

        reader.close();
    }

    // ---------- Montagem da SubMesh ----------
    private void buildSubMesh(SubMesh mesh, List<Float> verts, List<Float> uvs, List<Short> idx) {
        mesh.vertexBuffer = makeFloatBuffer(verts);
        mesh.texBuffer = makeFloatBuffer(uvs);
        mesh.indexBuffer = makeShortBuffer(idx);
        mesh.indexCount = idx.size();

        float[] normals = generateNormals(verts);
        mesh.normalBuffer = makeFloatBufferFromArray(normals);
    }

    // Gera normais por face (assume triângulos e vértices explodidos)
    private float[] generateNormals(List<Float> v) {
        if (v == null || v.size() < 9) return new float[0];

        float[] n = new float[v.size()];

        for (int i = 0; i < v.size(); i += 9) {
            float x1 = v.get(i);
            float y1 = v.get(i + 1);
            float z1 = v.get(i + 2);

            float x2 = v.get(i + 3);
            float y2 = v.get(i + 4);
            float z2 = v.get(i + 5);

            float x3 = v.get(i + 6);
            float y3 = v.get(i + 7);
            float z3 = v.get(i + 8);

            float ux = x2 - x1;
            float uy = y2 - y1;
            float uz = z2 - z1;

            float vx = x3 - x1;
            float vy = y3 - y1;
            float vz = z3 - z1;

            float nx = uy * vz - uz * vy;
            float ny = uz * vx - ux * vz;
            float nz = ux * vy - uy * vx;

            float len = (float) Math.sqrt(nx * nx + ny * ny + nz * nz);
            if (len != 0f) {
                nx /= len;
                ny /= len;
                nz /= len;
            }

            // atribui a mesma normal aos 3 vértices do triângulo
            for (int j = 0; j < 3; j++) {
                n[i + j * 3] = nx;
                n[i + j * 3 + 1] = ny;
                n[i + j * 3 + 2] = nz;
            }
        }
        return n;
    }

    // ---------- Helpers para buffers ----------
    private FloatBuffer makeFloatBuffer(List<Float> list) {
        if (list == null) return null;
        ByteBuffer bb = ByteBuffer.allocateDirect(list.size() * 4).order(ByteOrder.nativeOrder());
        FloatBuffer fb = bb.asFloatBuffer();
        for (Float f : list) fb.put(f);
        fb.position(0);
        return fb;
    }

    private FloatBuffer makeFloatBufferFromArray(float[] arr) {
        if (arr == null) return null;
        ByteBuffer bb = ByteBuffer.allocateDirect(arr.length * 4).order(ByteOrder.nativeOrder());
        FloatBuffer fb = bb.asFloatBuffer();
        fb.put(arr);
        fb.position(0);
        return fb;
    }

    private ShortBuffer makeShortBuffer(List<Short> list) {
        if (list == null) return null;
        ByteBuffer bb = ByteBuffer.allocateDirect(list.size() * 2).order(ByteOrder.nativeOrder());
        ShortBuffer sb = bb.asShortBuffer();
        for (Short s : list) sb.put(s);
        sb.position(0);
        return sb;
    }

    // ---------- Render ----------
    public void draw(GL10 gl) {
        for (SubMesh mesh : subMeshes) {
            if (mesh.texture != null) {
                if (mesh.texture.isGIF()) mesh.texture.updateGIFFrame(gl);
                if (mesh.texture.isAPNG()) mesh.texture.updateAPNGFrame(gl);
    
                gl.glEnable(GL10.GL_TEXTURE_2D);
                gl.glBindTexture(GL10.GL_TEXTURE_2D, mesh.texture.GetImage());
            } else {
                gl.glDisable(GL10.GL_TEXTURE_2D);
            }
    
            mesh.draw(gl); // desenha após atualizar/bindar a textura
        }
    }

    // ---------- SubMesh ----------
    static class SubMesh {
        FloatBuffer vertexBuffer;
        FloatBuffer texBuffer;
        FloatBuffer normalBuffer;
        ShortBuffer indexBuffer;
        int indexCount;
        AndroidGLTexture texture;

        void draw(GL10 gl) {
            // configura textura se houver
            if (texture != null) {
                gl.glEnable(GL10.GL_TEXTURE_2D);
                gl.glBindTexture(GL10.GL_TEXTURE_2D, texture.GetImage());
            } else {
                gl.glDisable(GL10.GL_TEXTURE_2D);
            }

            // habilita arrays
            gl.glEnableClientState(GL10.GL_VERTEX_ARRAY);
            gl.glEnableClientState(GL10.GL_TEXTURE_COORD_ARRAY);
            gl.glEnableClientState(GL10.GL_NORMAL_ARRAY);

            // ativa iluminação simples
            gl.glEnable(GL10.GL_LIGHTING);
            gl.glEnable(GL10.GL_LIGHT0);
            float[] ambient = {0.2f, 0.2f, 0.2f, 1f};
            float[] diffuse = {0.9f, 0.9f, 0.9f, 1f};
            float[] pos = {0f, 0f, 5f, 1f};
            gl.glLightfv(GL10.GL_LIGHT0, GL10.GL_AMBIENT, ambient, 0);
            gl.glLightfv(GL10.GL_LIGHT0, GL10.GL_DIFFUSE, diffuse, 0);
            gl.glLightfv(GL10.GL_LIGHT0, GL10.GL_POSITION, pos, 0);

            // ponteiros
            gl.glVertexPointer(3, GL10.GL_FLOAT, 0, vertexBuffer);
            gl.glTexCoordPointer(2, GL10.GL_FLOAT, 0, texBuffer);
            gl.glNormalPointer(GL10.GL_FLOAT, 0, normalBuffer);

            // desenha
            gl.glDrawElements(GL10.GL_TRIANGLES, indexCount, GL10.GL_UNSIGNED_SHORT, indexBuffer);

            // limpa
            gl.glDisableClientState(GL10.GL_VERTEX_ARRAY);
            gl.glDisableClientState(GL10.GL_TEXTURE_COORD_ARRAY);
            gl.glDisableClientState(GL10.GL_NORMAL_ARRAY);

            gl.glDisable(GL10.GL_LIGHTING);
        }
    }

    // ---------- MTL Parser ----------
    public static class MTLParser {
        public static Map<String, AndroidGLTexture> loadMTL(Context context, InputStream mtlStream) throws IOException {
            Map<String, AndroidGLTexture> materials = new HashMap<>();
            BufferedReader reader = new BufferedReader(new InputStreamReader(mtlStream));
            String line;
            String currentMaterial = null;

            while ((line = reader.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;

                String[] parts = line.split("\\s+");
                if (parts.length == 0) continue;

                if ("newmtl".equals(parts[0]) && parts.length >= 2) {
                    currentMaterial = parts[1];
                } else if ("map_Kd".equals(parts[0]) && currentMaterial != null && parts.length >= 2) {
                    String textureFile = parts[1];
                    // remove caminho e converte dds->png
                    textureFile = new File(textureFile).getName().replace(".dds", ".png");
                    try {
                        AndroidGLTexture texture = new AndroidGLTexture(Utility.GetGlobalWork().gl, textureFile);
                        materials.put(currentMaterial, texture);
                    } catch (Exception e) {
                        Log.w(TAG, "Falha ao carregar textura MTL: " + textureFile + " -> " + e);
                    }
                }
            }

            reader.close();
            return materials;
        }
    }

    // ---------- Factory com transform (createModel) ----------
    public static class AndroidGLModelWithTransform extends AndroidGLModel {
        private float posX = 0, posY = 0, posZ = -5;
        private float rotX = 0, rotY = 0, rotZ = 0;
        private float scale = 1f;

        public AndroidGLModelWithTransform(InputStream objStream) throws Exception {
            super(objStream);
        }
        
        public AndroidGLModelWithTransform(InputStream objStream, Map<String, AndroidGLTexture> textures) throws Exception {
            super(objStream, textures);
        }

        public void setPosition(float x, float y, float z) { posX = x; posY = y; posZ = z; }
        public void setRotation(float x, float y, float z) { rotX = x; rotY = y; rotZ = z; }
        public void setScale(float s) { scale = s; }

        @Override
        public void draw(GL10 gl) {
            gl.glPushMatrix();
            gl.glTranslatef(posX, posY, posZ);
            gl.glRotatef(rotX, 1, 0, 0);
            gl.glRotatef(rotY, 0, 1, 0);
            gl.glRotatef(rotZ, 0, 0, 1);
            gl.glScalef(scale, scale, scale);

            super.draw(gl);

            gl.glPopMatrix();
        }
    }

    /**
     * Factory helper: cria modelo com OBJ+MTL, aplica transform e retorna o objeto pronto.
     *
     * Observação: usa AndroidData.getFile(context, path) para localizar arquivos (do seu código).
     */
    public static AndroidGLModelWithTransform createModel(
            Context context,
            String objPath,
            String mtlPath,
            float x, float y, float z,
            float rotX, float rotY, float rotZ,
            float scale) throws Exception {

        // OBJ
        InputStream objStream = new FileInputStream(AndroidData.getFile(context, objPath));

        // se mtlPath for passado, carrega; caso contrário, o construtor do OBJ tentará ler mtllib
        Map<String, AndroidGLTexture> textures = null;
        if (mtlPath != null && !mtlPath.isEmpty()) {
            InputStream mtlStream = new FileInputStream(AndroidData.getFile(context, mtlPath));
            textures = MTLParser.loadMTL(context, mtlStream);
        }

        AndroidGLModelWithTransform model;
        if (textures != null) model = new AndroidGLModelWithTransform(objStream, textures);
        else model = new AndroidGLModelWithTransform(objStream);

        model.setPosition(x, y, z);
        model.setRotation(rotX, rotY, rotZ);
        model.setScale(scale);

        return model;
    }
}