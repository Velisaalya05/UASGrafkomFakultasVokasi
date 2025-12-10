// --- HEADER WAJIB UNTUK VISUAL STUDIO / WINDOWS ---
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES

#include <GL/glut.h>
#include <cmath>
#include <iostream>

// --- VARIABEL KAMERA GLOBAL ---
float angleX = 15.0f;    // Rotasi vertikal awal agar terlihat sedikit dari atas
float angleY = -30.0f;   // Rotasi horizontal awal agar terlihat 3/4 view
float zoom = 90.0f;      // Jarak kamera

// --- PALET WARNA (Disesuaikan dengan Gambar) ---
const float C_DINDING[3] = { 0.93f, 0.91f, 0.84f }; // Krem terang (off-white)
const float C_EMAS[3] = { 0.82f, 0.68f, 0.25f }; // Kuning emas tua (untuk pilar/lis)
const float C_ATAP[3] = { 0.65f, 0.25f, 0.15f }; // Merah bata/terakota
const float C_KACA[3] = { 0.30f, 0.50f, 0.70f }; // Biru reflektif
const float C_KUSEN[3] = { 0.30f, 0.20f, 0.15f }; // Coklat tua
const float C_LANTAI[3] = { 0.50f, 0.50f, 0.50f }; // Abu-abu beton
const float C_PAGAR[3] = { 0.60f, 0.30f, 0.20f }; // Merah kecoklatan untuk pagar
const float C_K10_PUTIH[3] = { 0.90f, 0.90f, 0.92f }; // Putih keabuan
const float C_K10_BIRU[3] = { 0.15f, 0.35f, 0.75f }; // Biru tua khas K10
const float C_K10_ORANYE[3] = { 0.90f, 0.40f, 0.10f }; // Oranye cerah
const float C_K10_KACA[3] = { 0.20f, 0.20f, 0.25f }; // Kaca gelap/hitam
// --- PALET WARNA KHUSUS ---
const float C_G3_PUTIH[3] = { 0.95f, 0.95f, 0.95f };
const float C_G3_ORANYE[3] = { 0.95f, 0.45f, 0.10f }; // Oranye cerah
const float C_G3_BIRU[3] = { 0.10f, 0.35f, 0.75f }; // Biru tua
const float C_G3_ATAP[3] = { 0.70f, 0.30f, 0.20f }; // Merah bata
const float C_G3_GELAP[3] = { 0.20f, 0.20f, 0.20f }; // Abu gelap/Hitam untuk kisi-kisi
const float C_TEKS_ORANYE[3] = { 0.95f, 0.55f, 0.0f }; //warna orange

// --- FUNGSI HELPER GEOMETRI DASAR ---

// Menggambar Kubus Solid dengan warna tertentu
void drawCube(float w, float h, float d, const float c[3]) {
    glColor3fv(c);
    glPushMatrix();
    glScalef(w, h, d);
    glutSolidCube(1.0f);
    glPopMatrix();
}

// Menggambar Silinder Vertikal
void drawCylinder(float rBase, float rTop, float h, const float c[3]) {
    glColor3fv(c);
    GLUquadricObj* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    glPushMatrix();
    glRotatef(-90, 1, 0, 0); // Putar agar berdiri tegak sepanjang sumbu Y
    gluCylinder(q, rBase, rTop, h, 32, 1);
    // Tutup atas dan bawah
    gluDisk(q, 0, rBase, 32, 1);
    glTranslatef(0, 0, h);
    gluDisk(q, 0, rTop, 32, 1);
    glPopMatrix();
    gluDeleteQuadric(q);
}

// --- MODUL BANGUNAN SPESIFIK ---

// Membuat satu set jendela (bingkai + kaca)
void drawJendelaSet(float w, float h) {
    // Bingkai (Kusen)
    drawCube(w, h, 0.2f, C_KUSEN);
    // Kaca (sedikit lebih kecil dan maju)
    glPushMatrix();
    glTranslatef(0, 0, 0.05f);
    drawCube(w * 0.85f, h * 0.85f, 0.2f, C_KACA);
    glPopMatrix();
}

// Membuat deretan pilar kecil untuk fasad
void drawPilarDeret(float startX, float endX, float y, float z, float height, int count) {
    float step = (endX - startX) / (count - 1);
    for (int i = 0; i < count; i++) {
        glPushMatrix();
        glTranslatef(startX + i * step, y, z);
        // Basis pilar (kotak emas kecil)
        drawCube(1.2f, 0.5f, 1.2f, C_EMAS);
        // Batang pilar (silinder emas)
        glTranslatef(0, 0.5f, 0);
        drawCylinder(0.5f, 0.5f, height - 0.5f, C_EMAS);
        glPopMatrix();
    }
}

// Membuat pagar balkon sederhana
void drawPagarBalkon(float w, float h, float d) {
    glColor3fv(C_PAGAR);
    // Rel atas dan bawah
    glPushMatrix(); glTranslatef(0, h, 0); glScalef(w, 0.1f, 0.1f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 0.1f, 0); glScalef(w, 0.1f, 0.1f); glutSolidCube(1.0f); glPopMatrix();
    // Jeruji vertikal
    int bars = (int)(w / 1.5f);
    float step = w / bars;
    for (int i = 0; i <= bars; i++) {
        glPushMatrix();
        glTranslatef(-w / 2 + i * step, h / 2, 0);
        glScalef(0.1f, h, 0.1f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }
}
// --- HELPER TEXT (Untuk Tulisan K 10) ---
void drawTextK10(float x, float y, float z) {
    glColor3f(0.0f, 0.0f, 0.0f); // Warna Hitam
    glRasterPos3f(x, y, z);
    const char* text = "K 10";
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);
    }
}

// Fungsi Atap Panjang Limasan
void drawAtapPanjang(float w, float h, float d) {
    float topW = w - 4.0f; // Bubungan atas lebih pendek dari alas
    float topD = d - 6.0f;

    glColor3fv(C_G3_ATAP);
    glBegin(GL_TRIANGLES);

    // Depan
    glNormal3f(0, 0.5f, 1);
    glVertex3f(-w / 2, 0, d / 2); glVertex3f(w / 2, 0, d / 2); glVertex3f(topW / 2, h, topD / 2);
    glVertex3f(-w / 2, 0, d / 2); glVertex3f(topW / 2, h, topD / 2); glVertex3f(-topW / 2, h, topD / 2);

    // Belakang
    glNormal3f(0, 0.5f, -1);
    glVertex3f(-w / 2, 0, -d / 2); glVertex3f(-topW / 2, h, -topD / 2); glVertex3f(topW / 2, h, -topD / 2);
    glVertex3f(-w / 2, 0, -d / 2); glVertex3f(topW / 2, h, -topD / 2); glVertex3f(w / 2, 0, -d / 2);

    // Kiri
    glNormal3f(-1, 0.5f, 0);
    glVertex3f(-w / 2, 0, -d / 2); glVertex3f(-w / 2, 0, d / 2); glVertex3f(-topW / 2, h, topD / 2);
    glVertex3f(-w / 2, 0, -d / 2); glVertex3f(-topW / 2, h, topD / 2); glVertex3f(-topW / 2, h, -topD / 2);

    // Kanan
    glNormal3f(1, 0.5f, 0);
    glVertex3f(w / 2, 0, -d / 2); glVertex3f(topW / 2, h, -topD / 2); glVertex3f(topW / 2, h, topD / 2);
    glVertex3f(w / 2, 0, -d / 2); glVertex3f(topW / 2, h, topD / 2); glVertex3f(w / 2, 0, d / 2);
    glEnd();
}

// Helper: Membuat Balok Penyusun Huruf
// x, y: Posisi lokal huruf
// w, h: Lebar dan tinggi balok
void drawBar(float x, float y, float w, float h) {
    glPushMatrix();
    // Geser ke posisi yang tepat (pivot di sudut kiri bawah)
    glTranslatef(x + w / 2.0f, y + h / 2.0f, 0.0f);
    glScalef(w, h, 1.0f); // Ketebalan huruf Z = 1.0f
    glutSolidCube(1.0f);
    glPopMatrix();
}

// --- DEFINISI HURUF (GRID 3x5) ---

void huruf_F() {
    drawBar(0, 0, 1, 5); // Tiang kiri
    drawBar(1, 4, 2, 1); // Garis atas
    drawBar(1, 2, 1, 1); // Garis tengah pendek
}

void huruf_A() {
    drawBar(0, 0, 1, 5); // Tiang kiri
    drawBar(2, 0, 1, 5); // Tiang kanan
    drawBar(1, 4, 1, 1); // Topi
    drawBar(1, 2, 1, 1); // Tengah
}

void huruf_K() {
    drawBar(0, 0, 1, 5); // Tiang kiri
    drawBar(1, 2, 1, 1); // Penghubung tengah
    drawBar(2, 3, 1, 2); // Kaki atas kanan
    drawBar(2, 0, 1, 2); // Kaki bawah kanan
}

void huruf_U() {
    drawBar(0, 0, 1, 5); // Tiang kiri
    drawBar(2, 0, 1, 5); // Tiang kanan
    drawBar(1, 0, 1, 1); // Alas bawah
}

void huruf_L() {
    drawBar(0, 0, 1, 5); // Tiang kiri
    drawBar(1, 0, 2, 1); // Alas bawah
}

void huruf_T() {
    drawBar(1, 0, 1, 5); // Tiang tengah
    drawBar(0, 4, 3, 1); // Atap lebar
}

void huruf_S() {
    drawBar(0, 0, 3, 1); // Bawah
    drawBar(2, 0, 1, 3); // Kanan bawah
    drawBar(0, 2, 3, 1); // Tengah
    drawBar(0, 2, 1, 3); // Kiri atas
    drawBar(0, 4, 3, 1); // Atap
}

void huruf_V() {
    drawBar(0, 2, 1, 3); // Kiri atas
    drawBar(2, 2, 1, 3); // Kanan atas
    drawBar(0, 0, 3, 2); // Dasar U/V tebal (simplified Voxel style)
    // Koreksi agar lebih V:
    // (Model Voxel sederhana biasanya mirip U tapi lancip di bawah, 
    //  kita pakai model U yang dimodif sedikit atau standar blok)
}
// Revisi Huruf V agar lebih mirip gambar (Voxel style)
void huruf_V_Voxel() {
    drawBar(0, 1, 1, 4); // Kiri
    drawBar(2, 1, 1, 4); // Kanan
    drawBar(1, 0, 1, 1); // Titik bawah tengah
}

void huruf_O() {
    drawBar(0, 0, 1, 5); // Kiri
    drawBar(2, 0, 1, 5); // Kanan
    drawBar(1, 0, 1, 1); // Bawah
    drawBar(1, 4, 1, 1); // Atas
}

void huruf_I() {
    drawBar(1, 0, 1, 5); // Tiang tengah (lebar 1)
    // Opsional: Topi dan sepatu
    drawBar(0, 0, 3, 1);
    drawBar(0, 4, 3, 1);
}
// Versi I simple (batang doang)
void huruf_I_Simple() {
    drawBar(0, 0, 1, 5);
}

// --- KOMPONEN UTAMA GEDUNG ---

// 1. Badan Utama Gedung (2 Lantai + Sayap)
void drawBadanGedung(float totalW, float floorH, float totalD) {
    float halfW = totalW / 2.0f;

    // --- Lantai 1 (Dasar) ---
    glPushMatrix();
    glTranslatef(0, floorH / 2, 0);
    drawCube(totalW, floorH, totalD, C_DINDING);
    glPopMatrix();

    // Lis Emas pemisah lantai 1 dan 2
    glPushMatrix();
    glTranslatef(0, floorH, 0);
    drawCube(totalW + 1.0f, 0.8f, totalD + 1.0f, C_EMAS);
    glPopMatrix();

    // --- Lantai 2 ---
    glPushMatrix();
    glTranslatef(0, floorH + 0.8f + floorH / 2, 0);
    drawCube(totalW, floorH, totalD, C_DINDING);
    glPopMatrix();

    // Lis Emas atas (sebelum atap)
    glPushMatrix();
    glTranslatef(0, floorH * 2 + 0.8f, 0);
    drawCube(totalW + 1.0f, 0.8f, totalD + 1.0f, C_EMAS);
    glPopMatrix();

    // --- Detail Fasad (Jendela & Pilar Sayap) ---
    float frontZ = totalD / 2.0f;
    float winY1 = floorH / 2 + 1.0f;
    float winY2 = floorH + 0.8f + floorH / 2 + 1.0f;
    float pilarH = floorH - 0.5f;

    // Pilar Sayap Kiri & Kanan (Lantai 1 & 2)
    // Kiri
    drawPilarDeret(-halfW + 2.0f, -10.0f, 0, frontZ + 0.5f, pilarH, 3);
    drawPilarDeret(-halfW + 2.0f, -10.0f, floorH + 0.8f, frontZ + 0.5f, pilarH, 3);
    // Kanan
    drawPilarDeret(10.0f, halfW - 2.0f, 0, frontZ + 0.5f, pilarH, 3);
    drawPilarDeret(10.0f, halfW - 2.0f, floorH + 0.8f, frontZ + 0.5f, pilarH, 3);

    // Jendela Sayap (Grup 3 jendela)
    float jW = 2.5f; float jH = 3.0f; float gap = 3.0f;
    // Kiri Lantai 1 & 2
    for (int i = 0; i < 3; i++) {
        glPushMatrix(); glTranslatef(-halfW + 4.0f + i * gap, winY1, frontZ); drawJendelaSet(jW, jH); glPopMatrix();
        glPushMatrix(); glTranslatef(-halfW + 4.0f + i * gap, winY2, frontZ); drawJendelaSet(jW, jH); glPopMatrix();
    }
    // Kanan Lantai 1 & 2
    for (int i = 0; i < 3; i++) {
        glPushMatrix(); glTranslatef(halfW - 4.0f - i * gap, winY1, frontZ); drawJendelaSet(jW, jH); glPopMatrix();
        glPushMatrix(); glTranslatef(halfW - 4.0f - i * gap, winY2, frontZ); drawJendelaSet(jW, jH); glPopMatrix();
    }

    // Pagar Balkon Lantai 2 (Sayap Kiri & Kanan)
    glPushMatrix(); glTranslatef(-halfW / 2 - 4.0f, floorH + 0.8f, frontZ + 0.5f); drawPagarBalkon(halfW - 8.0f, 2.0f, 0.2f); glPopMatrix();
    glPushMatrix(); glTranslatef(halfW / 2 + 4.0f, floorH + 0.8f, frontZ + 0.5f); drawPagarBalkon(halfW - 8.0f, 2.0f, 0.2f); glPopMatrix();
}

// 2. Teras Tengah (Portico) yang Menonjol
void drawTerasTengah(float floorH, float mainD) {
    float terasW = 18.0f;
    float terasD = 8.0f;
    float terasZ = mainD / 2.0f + terasD / 2.0f;
    float tallPilarH = floorH * 2 + 0.8f + 4.0f; // Sampai ke atap segitiga

    glPushMatrix();
    glTranslatef(0, 0, terasZ);

    // Lantai Teras Dasar & Tangga
    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glTranslatef(0, i * 0.3f, -i * 0.5f);
        drawCube(terasW + 2.0f - i * 0.5f, 0.3f, terasD + i * 0.5f, C_LANTAI);
        glPopMatrix();
    }

    // Pilar Utama Besar (Dua di depan)
    float pilarX = terasW / 2.0f - 1.5f;
    glPushMatrix(); glTranslatef(-pilarX, 0.9f, terasD / 2.0f - 1.5f); drawCube(2.0f, 0.5f, 2.0f, C_EMAS); glTranslatef(0, 0.5f, 0); drawCylinder(1.0f, 1.0f, tallPilarH, C_EMAS); glPopMatrix();
    glPushMatrix(); glTranslatef(pilarX, 0.9f, terasD / 2.0f - 1.5f);  drawCube(2.0f, 0.5f, 2.0f, C_EMAS); glTranslatef(0, 0.5f, 0); drawCylinder(1.0f, 1.0f, tallPilarH, C_EMAS); glPopMatrix();

    // Pilar Pendukung Belakang (Dua di dekat dinding utama)
    glPushMatrix(); glTranslatef(-pilarX, 0.9f, -terasD / 2.0f + 1.0f); drawCube(1.8f, 0.5f, 1.8f, C_EMAS); glTranslatef(0, 0.5f, 0); drawCylinder(0.8f, 0.8f, floorH * 2, C_EMAS); glPopMatrix();
    glPushMatrix(); glTranslatef(pilarX, 0.9f, -terasD / 2.0f + 1.0f);  drawCube(1.8f, 0.5f, 1.8f, C_EMAS); glTranslatef(0, 0.5f, 0); drawCylinder(0.8f, 0.8f, floorH * 2, C_EMAS); glPopMatrix();

    // --- MULAI PERBAIKAN BALKON ---

    // 1. Lantai Balkon Dasar (Bagian Kotak di belakang lengkungan)
    glPushMatrix();
    glTranslatef(0, floorH + 0.8f, 0);
    drawCube(terasW, 1.0f, terasD, C_EMAS);
    glPopMatrix();

    // 2. Balkon Melengkung SOLID (Menggunakan Primitive GL, bukan Cube)
    glPushMatrix();
    // Posisikan di ujung depan teras kotak
    glTranslatef(0, floorH + 0.8f, terasD / 2.0f);

    float radius = terasW / 2.0f;
    float wallHeight = 2.0f;      // Tinggi dinding balkon emas
    float railHeight = 0.5f;      // Tinggi pagar merah
    int segments = 36;            // Semakin tinggi angka ini, semakin mulus lengkungannya

    // A. Gambar LANTAI LENGKUNG (Alas) agar tidak bolong bawahnya
    glColor3fv(C_EMAS);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);       // Normal ke atas
    glVertex3f(0, 0.5f, 0);    // Titik pusat (sedikit naik biar sejajar permukaan)
    for (int i = 0; i <= segments; ++i) {
        float theta = M_PI * (float)i / (float)segments; // 0 sampai 180 derajat
        float x = -cos(theta) * radius; // Negatif cos agar melengkung ke depan (Z+)
        float z = sin(theta) * radius;
        glVertex3f(x, 0.5f, z);
    }
    glEnd();

    // B. Gambar DINDING LENGKUNG SOLID (Dinding Emas)
    // Menggunakan QUAD_STRIP untuk menghubungkan titik-titik menjadi dinding mulus
    glColor3fv(C_EMAS);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; ++i) {
        float theta = M_PI * (float)i / (float)segments;
        float x = -cos(theta) * radius;
        float z = sin(theta) * radius;

        // Normal menghadap keluar sesuai arah jari-jari lingkaran
        glNormal3f(-cos(theta), 0, sin(theta));

        glVertex3f(x, wallHeight, z); // Titik Atas Dinding
        glVertex3f(x, 0.0f, z);       // Titik Bawah Dinding
    }
    glEnd();

    // C. Gambar PAGAR ATAS MERAH SOLID
    // Sama seperti dinding, tapi lebih tipis/di atasnya
    glColor3fv(C_PAGAR); // Pastikan konstanta C_PAGAR ada (misal {0.6f, 0.3f, 0.2f})
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; ++i) {
        float theta = M_PI * (float)i / (float)segments;
        float x = -cos(theta) * radius;
        float z = sin(theta) * radius;

        glNormal3f(-cos(theta), 0, sin(theta));

        glVertex3f(x, wallHeight + railHeight, z); // Titik Atas Pagar
        glVertex3f(x, wallHeight, z);              // Titik Bawah Pagar (nempel dinding)
    }
    glEnd();

    // D. Penutup Atas Pagar/Dinding (Agar terlihat tebal jika dilihat dari atas)
    // Kita buat strip melingkar untuk menutup ketebalan dinding
    float thickness = 0.5f; // Ketebalan dinding
    glColor3fv(C_PAGAR);
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0, 1, 0); // Menghadap atas
    for (int i = 0; i <= segments; ++i) {
        float theta = M_PI * (float)i / (float)segments;
        float xOut = -cos(theta) * radius;
        float zOut = sin(theta) * radius;
        float xIn = -cos(theta) * (radius - thickness);
        float zIn = sin(theta) * (radius - thickness);

        glVertex3f(xOut, wallHeight + railHeight, zOut);
        glVertex3f(xIn, wallHeight + railHeight, zIn);
    }
    glEnd();

    glPopMatrix();


    // Pintu Utama (Lantai 1 belakang)
    glPushMatrix();
    glTranslatef(0, 3.0f, -terasD / 2.0f + 0.2f);
    drawCube(4.0f, 5.0f, 0.5f, C_KUSEN); // Kusen pintu besar
    // Kaca pintu
    glTranslatef(-1.0f, 0, 0.1f); drawCube(1.8f, 4.5f, 0.1f, C_KACA);
    glTranslatef(2.0f, 0, 0.0f); drawCube(1.8f, 4.5f, 0.1f, C_KACA);
    glPopMatrix();

    // Jendela di atas pintu utama (Lantai 2 belakang)
    glPushMatrix();
    glTranslatef(0, floorH + 0.8f + 3.0f, -terasD / 2.0f + 0.2f);
    drawJendelaSet(5.0f, 3.0f);
    glPopMatrix();

    glPopMatrix(); // End Teras Scope
}

// 3. Atap Kompleks
void drawAtapKompleks(float totalW, float floorH, float totalD) {
    float roofBaseY = floorH * 2 + 0.8f * 2;
    float roofHeight = 8.0f;
    float overhang = 2.5f;
    float w = totalW / 2.0f + overhang;
    float d = totalD / 2.0f + overhang;
    float topW = w - roofHeight * 1.5f; // Lebar bubungan atas
    float topD = d - roofHeight * 1.5f;

    // --- Atap Utama (Limasan / Hipped Roof) ---
    glPushMatrix();
    glTranslatef(0, roofBaseY, 0);
    glColor3fv(C_ATAP);
    glBegin(GL_TRIANGLES);
    // Depan (Trapesium dibagi jadi 1 quad + 2 triangles, pakai triangles semua biar mudah)
    // Sisi miring depan
    glNormal3f(0, 0.7f, 1);
    glVertex3f(-w, 0, d); glVertex3f(w, 0, d); glVertex3f(topW, roofHeight, topD);
    glVertex3f(-w, 0, d); glVertex3f(topW, roofHeight, topD); glVertex3f(-topW, roofHeight, topD);
    // Sisi miring belakang
    glNormal3f(0, 0.7f, -1);
    glVertex3f(-w, 0, -d); glVertex3f(-topW, roofHeight, -topD); glVertex3f(topW, roofHeight, -topD);
    glVertex3f(-w, 0, -d); glVertex3f(topW, roofHeight, -topD); glVertex3f(w, 0, -d);
    // Sisi miring kiri
    glNormal3f(-1, 0.7f, 0);
    glVertex3f(-w, 0, -d); glVertex3f(-topW, roofHeight, topD); glVertex3f(-topW, roofHeight, -topD);
    glVertex3f(-w, 0, -d); glVertex3f(-w, 0, d); glVertex3f(-topW, roofHeight, topD);
    // Sisi miring kanan
    glNormal3f(1, 0.7f, 0);
    glVertex3f(w, 0, -d); glVertex3f(topW, roofHeight, -topD); glVertex3f(topW, roofHeight, topD);
    glVertex3f(w, 0, -d); glVertex3f(topW, roofHeight, topD); glVertex3f(w, 0, d);
    glEnd();
    // Tutup atas (bubungan)
    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glVertex3f(-topW, roofHeight, topD); glVertex3f(topW, roofHeight, topD);
    glVertex3f(topW, roofHeight, -topD); glVertex3f(-topW, roofHeight, -topD);
    glEnd();
    glPopMatrix();

    // --- Atap Segitiga Tengah (Gable Roof untuk Teras) ---
    float terasZ = totalD / 2.0f + 4.0f;
    float gableW = 18.0f + 2.0f; // Sedikit lebih lebar dari teras
    float gableH = 7.0f;
    float gableBaseY = roofBaseY + 1.0f; // Sedikit lebih tinggi dari base atap utama
    float gableTipZ = terasZ + 6.0f; // Ujung depan atap segitiga

    glPushMatrix();
    glTranslatef(0, gableBaseY, 0);

    // Dinding Segitiga Depan (Pediment) - Warna Krem
    glColor3fv(C_DINDING);
    glBegin(GL_TRIANGLES);
    glNormal3f(0, 0, 1);
    glVertex3f(-gableW / 2, 0, terasZ);
    glVertex3f(gableW / 2, 0, terasZ);
    glVertex3f(0, gableH, terasZ);
    glEnd();

    // Lis Emas di pinggir segitiga
    glColor3fv(C_EMAS);
    glLineWidth(5.0f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(-gableW / 2, 0, terasZ + 0.1f);
    glVertex3f(gableW / 2, 0, terasZ + 0.1f);
    glVertex3f(0, gableH, terasZ + 0.1f);
    glEnd();

    // Placeholder untuk Logo/Teks "FAKULTAS VOKASI" (Lingkaran Biru)
    glPushMatrix();
    glTranslatef(0, gableH / 2.0f, terasZ + 0.2f);
    glColor3f(0.1f, 0.3f, 0.6f); // Biru logo
    GLUquadricObj* logo = gluNewQuadric();
    gluDisk(logo, 0, 1.5f, 24, 1);
    gluDeleteQuadric(logo);
    glPopMatrix();

    // Atap Merah Segitiga (Genteng)
    glColor3fv(C_ATAP);
    glBegin(GL_TRIANGLES);
    // Sisi Kiri
    glNormal3f(-0.5f, 0.5f, 0);
    glVertex3f(-gableW / 2 - 1.0f, -1.0f, terasZ - 2.0f); // Kiri belakang bawah
    glVertex3f(0, gableH + 0.5f, terasZ - 2.0f);       // Puncak belakang
    glVertex3f(0, gableH + 0.5f, gableTipZ);          // Puncak depan

    glVertex3f(-gableW / 2 - 1.0f, -1.0f, terasZ - 2.0f);
    glVertex3f(0, gableH + 0.5f, gableTipZ);
    glVertex3f(-gableW / 2 - 1.0f, -1.0f, gableTipZ); // Kiri depan bawah

    // Sisi Kanan
    glNormal3f(0.5f, 0.5f, 0);
    glVertex3f(gableW / 2 + 1.0f, -1.0f, terasZ - 2.0f); // Kanan belakang bawah
    glVertex3f(0, gableH + 0.5f, gableTipZ);          // Puncak depan
    glVertex3f(0, gableH + 0.5f, terasZ - 2.0f);       // Puncak belakang

    glVertex3f(gableW / 2 + 1.0f, -1.0f, terasZ - 2.0f);
    glVertex3f(gableW / 2 + 1.0f, -1.0f, gableTipZ); // Kanan depan bawah
    glVertex3f(0, gableH + 0.5f, gableTipZ);
    glEnd();

    glPopMatrix();
}


// --- FUNGSI GAMBAR UTAMA (DIRAKIT DISINI) ---
void drawGedungVokasiFinal() {
    float totalWidth = 60.0f;
    float floorHeight = 6.0f;
    float totalDepth = 15.0f;

    glPushMatrix();
    // Angkat sedikit agar lantai pas di Y=0
    glTranslatef(0, 0.1f, 0);

    // 1. Gambar Badan Utama & Sayap
    drawBadanGedung(totalWidth, floorHeight, totalDepth);

    // 2. Gambar Teras Tengah Menonjol
    drawTerasTengah(floorHeight, totalDepth);

    // 3. Gambar Atap Kompleks
    drawAtapKompleks(totalWidth, floorHeight, totalDepth);

    glPopMatrix();

    // Lantai Dasar (Tanah/Rumput)
    glPushMatrix();
    glTranslatef(0, -0.5f, 0);
    glColor3f(0.2f, 0.5f, 0.2f); // Hijau rumput
    glScalef(150.0f, 1.0f, 150.0f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

// --- FUNGSI UTAMA RENDER TEKS ---
void drawTextFakultasVokasi(float x, float y, float z, float scale) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, scale); // Perbesar ukuran teks
    glColor3fv(C_TEKS_ORANYE);

    float space = 4.0f; // Jarak antar huruf

    // KATA: FAKULTAS
    huruf_F(); glTranslatef(space, 0, 0);
    huruf_A(); glTranslatef(space, 0, 0);
    huruf_K(); glTranslatef(space, 0, 0);
    huruf_U(); glTranslatef(space, 0, 0);
    huruf_L(); glTranslatef(space, 0, 0);
    huruf_T(); glTranslatef(space, 0, 0);
    huruf_A(); glTranslatef(space, 0, 0);
    huruf_S(); glTranslatef(space, 0, 0);

    glTranslatef(space * 2.0f, 0, 0); // Jarak Spasi Antar Kata yang lebih lebar

    // KATA: VOKASI
    huruf_V_Voxel(); glTranslatef(space, 0, 0);
    huruf_O();       glTranslatef(space, 0, 0);
    huruf_K();       glTranslatef(space, 0, 0);
    huruf_A();       glTranslatef(space, 0, 0);
    huruf_S();       glTranslatef(space, 0, 0);
    huruf_I_Simple();

    glPopMatrix();
}

// --- FUNGSI MENGGAMBAR GEDUNG K10 ---
void drawGedungK10(float x, float z, float rotation) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(rotation, 0, 1, 0);

    float W = 14.0f; // Lebar
    float H = 10.0f; // Tinggi
    float D = 12.0f; // Kedalaman
    float floorH = H / 2.5f;

    // 1. BADAN UTAMA (Kotak Putih Besar)
    glPushMatrix();
    glTranslatef(0, H / 2, 0);
    drawCube(W, H, D, C_K10_PUTIH);
    glPopMatrix();

    // Atap Beton Datar (Sedikit lebih lebar)
    glPushMatrix();
    glTranslatef(0, H, 0);
    drawCube(W + 0.5f, 0.5f, D + 0.5f, C_K10_PUTIH);
    glPopMatrix();

    // 2. AKSEN BIRU VERTIKAL (Ciri Khas)
    float blueW = 1.0f;
    float blueD = 0.5f;
    // Biru Kiri
    glPushMatrix();
    glTranslatef(-2.5f, H / 2, D / 2 + blueD);
    drawCube(blueW, H + 1.0f, blueD * 2, C_K10_BIRU);
    glPopMatrix();
    // Biru Kanan
    glPushMatrix();
    glTranslatef(2.5f, H / 2, D / 2 + blueD);
    drawCube(blueW, H + 1.0f, blueD * 2, C_K10_BIRU);
    glPopMatrix();
    // Balok Biru Horizontal Atas (Penghubung)
    glPushMatrix();
    glTranslatef(0, H - 1.0f, D / 2 + blueD);
    drawCube(6.0f, 0.8f, blueD, C_K10_BIRU);
    glPopMatrix();

    // 3. BALKON LENGKUNG "K 10" (Lantai 2)
    // Kita buat setengah lingkaran menggunakan loop kubus kecil
    glPushMatrix();
    glTranslatef(0, floorH + 2.0f, D / 2); // Posisi ketinggian balkon
    float radius = 3.5f;
    int segments = 20;

    // Lantai Balkon Lengkung
    glColor3fv(C_K10_PUTIH);
    for (int i = 0; i <= segments; i++) {
        float angle = M_PI * (float)i / (float)segments; // 0 sampai 180 derajat
        float px = cos(angle) * radius; // Terbalik agar melengkung ke depan
        float pz = sin(angle) * radius;

        glPushMatrix();
        glTranslatef(-px, 0, pz); // -px untuk membalik arah lengkungan
        glRotatef((angle * 180 / M_PI), 0, 1, 0);

        // Dinding Balkon Putih (Tempat tulisan K10)
        drawCube(0.6f, 1.5f, 0.2f, C_K10_PUTIH);

        // List Biru di atas balkon
        glTranslatef(0, 0.8f, 0);
        drawCube(0.65f, 0.2f, 0.25f, C_K10_BIRU);
        glPopMatrix();
    }

    // Tulisan "K 10" (Manual placement di tengah lengkungan)
    drawTextK10(-0.5f, 0.0f, radius + 0.1f);
    glPopMatrix();

    // 4. PILAR ORANYE (Di dalam balkon & teras bawah)
    // Pilar Oranye Bawah (Kiri & Kanan Pintu)
    glPushMatrix(); glTranslatef(-3.5f, 0, D / 2 - 1.0f); drawCylinder(0.4f, 0.4f, floorH, C_K10_ORANYE); glPopMatrix();
    glPushMatrix(); glTranslatef(3.5f, 0, D / 2 - 1.0f); drawCylinder(0.4f, 0.4f, floorH, C_K10_ORANYE); glPopMatrix();

    // Pilar Oranye Atas (Di Balkon)
    glPushMatrix(); glTranslatef(-3.5f, floorH, D / 2 - 1.0f); drawCylinder(0.4f, 0.4f, floorH, C_K10_ORANYE); glPopMatrix();
    glPushMatrix(); glTranslatef(3.5f, floorH, D / 2 - 1.0f); drawCylinder(0.4f, 0.4f, floorH, C_K10_ORANYE); glPopMatrix();


    // 5. DETAIL SAMPING KIRI (Ventilasi Horizontal)
    // Seperti pada gambar, ada 3 garis ventilasi di dinding kiri yang menonjol
    float ventW = 1.5f;
    float ventDepth = 3.0f;
    float sideX = -W / 2 + 0.1f; // Menempel di sisi kiri
    float sideZ = D / 4;

    // Frame Ventilasi
    glPushMatrix();
    glTranslatef(sideX, H - 3.0f, sideZ);
    // 3 Baris Ventilasi
    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glTranslatef(0, -i * 1.2f, 0);
        drawCube(0.5f, 0.8f, ventDepth, C_K10_KACA); // Kaca gelap
        // Lis frame
        drawCube(0.6f, 0.1f, ventDepth + 0.2f, C_K10_PUTIH);
        glPopMatrix();
    }
    glPopMatrix();

    // 6. PINTU & JENDELA
    // Pintu Utama Kaca
    glPushMatrix();
    glTranslatef(0, 1.5f, D / 2 + 0.1f);
    drawCube(2.5f, 3.0f, 0.1f, C_K10_KACA);
    glPopMatrix();

    // Jendela Vertikal Panjang (Di belakang pilar biru)
    glPushMatrix();
    glTranslatef(-1.5f, H / 2, D / 2 + 0.05f);
    drawCube(1.0f, H - 2.0f, 0.1f, C_K10_KACA);
    glPopMatrix();

    glPopMatrix(); // End Gedung K10
}

void drawGedungBelakang(float posX, float posZ, float rotationY) {
    glPushMatrix();
    glTranslatef(posX, 0, posZ);
    glRotatef(rotationY, 0, 1, 0);

    float totalW = 40.0f; // Gedung panjang
    float totalH = 9.0f;  // 2 Lantai
    float totalD = 10.0f;
    float floorH = totalH / 2.0f;

    // 1. BADAN UTAMA (PUTIH)
    glPushMatrix();
    glTranslatef(0, totalH / 2, 0);
    drawCube(totalW, totalH, totalD, C_G3_PUTIH);
    glPopMatrix();

    // 2. ATAP PANJANG
    glPushMatrix();
    glTranslatef(0, totalH, 0);
    drawAtapPanjang(totalW + 2.0f, 4.0f, totalD + 2.0f);
    glPopMatrix();

    // 3. PILAR ORANYE (REPETISI)
    // Kita buat deretan pilar oranye di sepanjang depan gedung
    int numPillars = 8;
    float startX = -totalW / 2 + 2.0f;
    float stepX = (totalW - 4.0f) / (numPillars - 1);
    float frontZ = totalD / 2;

    for (int i = 0; i < numPillars; i++) {
        float px = startX + i * stepX;

        // Lewati bagian tengah (biar tidak nabrak gerbang biru)
        if (px > -4.0f && px < 4.0f) continue;

        glPushMatrix();
        glTranslatef(px, totalH / 2, frontZ + 0.2f); // Sedikit menonjol
        drawCube(1.2f, totalH, 0.5f, C_G3_ORANYE);
        glPopMatrix();

        // KISI-KISI HITAM (Lantai 2 antar pilar)
        // Jika bukan pilar terakhir, gambar kisi-kisi di kanannya
        if (i < numPillars - 1 && !(px > -6.0f && px < 2.0f)) {
            glPushMatrix();
            glTranslatef(px + stepX / 2, floorH + floorH / 2, frontZ + 0.1f);
            // Gambar 3 baris kisi-kisi
            for (int k = 0; k < 3; k++) {
                glPushMatrix();
                glTranslatef(0, k * 1.0f - 1.0f, 0);
                drawCube(stepX - 1.2f, 0.6f, 0.2f, C_G3_GELAP);
                glPopMatrix();
            }
            glPopMatrix();
        }
    }

    // 4. GERBANG TENGAH BIRU (HIGHLIGHT)
    // Kotak biru besar menonjol di tengah
    float gateW = 8.0f;
    float gateH = totalH - 1.0f;
    float gateD = 1.5f;

    glPushMatrix();
    glTranslatef(0, gateH / 2, frontZ + gateD / 2);

    // Tiang Biru Kiri
    glPushMatrix(); glTranslatef(-gateW / 2 + 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();
    // Tiang Biru Kanan
    glPushMatrix(); glTranslatef(gateW / 2 - 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();
    // Balok Biru Atas
    glPushMatrix(); glTranslatef(0, gateH / 2 - 1.0f, 0); drawCube(gateW, 2.0f, gateD, C_G3_BIRU); glPopMatrix();
    // Balok Biru Tengah (Pemisah Lantai 1 & 2)
    glPushMatrix(); glTranslatef(0, 0, 0); drawCube(gateW, 1.5f, gateD, C_G3_BIRU); glPopMatrix();

    glPopMatrix();

    // Pintu Kaca Masuk
    glPushMatrix();
    glTranslatef(0, 2.0f, frontZ + 0.1f);
    drawCube(4.0f, 4.0f, 0.2f, C_G3_GELAP); // Kaca gelap
    glPopMatrix();

    // 5. DETAIL KANOPI / SUNSHADE (Lantai 1)
    // Kanopi hitam miring di bawah jendela lantai 1
    glPushMatrix();
    glTranslatef(0, 3.5f, frontZ + 1.0f);
    glRotatef(30, 1, 0, 0); // Miring
    // Kiri
    glPushMatrix(); glTranslatef(-10.0f, 0, 0); drawCube(15.0f, 0.1f, 1.5f, C_G3_GELAP); glPopMatrix();
    // Kanan
    glPushMatrix(); glTranslatef(10.0f, 0, 0); drawCube(15.0f, 0.1f, 1.5f, C_G3_GELAP); glPopMatrix();
    glPopMatrix();

    glPopMatrix(); // End Gedung Belakang
}

void drawGedungSamping(float posX, float posZ, float rotationY) {
    glPushMatrix();
    glTranslatef(posX, 0, posZ);
    glRotatef(rotationY + 90.0f, 0, 1, 0);

    float totalW = 40.0f;
    float totalH = 9.0f;
    float totalD = 10.0f;
    float floorH = totalH / 2.0f;

    // 1. BADAN UTAMA (PUTIH)
    glPushMatrix();
    glTranslatef(0, totalH / 2, 0);
    drawCube(totalW, totalH, totalD, C_G3_PUTIH);
    glPopMatrix();

    // 2. ATAP PANJANG
    glPushMatrix();
    glTranslatef(0, totalH, 0);
    drawAtapPanjang(totalW + 2.0f, 4.0f, totalD + 2.0f);
    glPopMatrix();

    // 3. PILAR ORANYE (REPETISI)
    // Kita buat deretan pilar oranye di sepanjang depan gedung
    int numPillars = 8;
    float startX = -totalW / 2 + 2.0f;
    float stepX = (totalW - 4.0f) / (numPillars - 1);
    float frontZ = totalD / 2;

    for (int i = 0; i < numPillars; i++) {
        float px = startX + i * stepX;

        // Lewati bagian tengah (biar tidak nabrak gerbang biru)
        if (px > -4.0f && px < 4.0f) continue;

        glPushMatrix();
        glTranslatef(px, totalH / 2, frontZ + 0.2f); // Sedikit menonjol
        drawCube(1.2f, totalH, 0.5f, C_G3_ORANYE);
        glPopMatrix();

        // KISI-KISI HITAM (Lantai 2 antar pilar)
        // Jika bukan pilar terakhir, gambar kisi-kisi di kanannya
        if (i < numPillars - 1 && !(px > -6.0f && px < 2.0f)) {
            glPushMatrix();
            glTranslatef(px + stepX / 2, floorH + floorH / 2, frontZ + 0.1f);
            // Gambar 3 baris kisi-kisi
            for (int k = 0; k < 3; k++) {
                glPushMatrix();
                glTranslatef(0, k * 1.0f - 1.0f, 0);
                drawCube(stepX - 1.2f, 0.6f, 0.2f, C_G3_GELAP);
                glPopMatrix();
            }
            glPopMatrix();
        }
    }

    // 4. GERBANG TENGAH BIRU (HIGHLIGHT)
    // Kotak biru besar menonjol di tengah
    float gateW = 8.0f;
    float gateH = totalH - 1.0f;
    float gateD = 1.5f;

    glPushMatrix();
    glTranslatef(0, gateH / 2, frontZ + gateD / 2);

    // Tiang Biru Kiri
    glPushMatrix(); glTranslatef(-gateW / 2 + 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();
    // Tiang Biru Kanan
    glPushMatrix(); glTranslatef(gateW / 2 - 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();
    // Balok Biru Atas
    glPushMatrix(); glTranslatef(0, gateH / 2 - 1.0f, 0); drawCube(gateW, 2.0f, gateD, C_G3_BIRU); glPopMatrix();
    // Balok Biru Tengah (Pemisah Lantai 1 & 2)
    glPushMatrix(); glTranslatef(0, 0, 0); drawCube(gateW, 1.5f, gateD, C_G3_BIRU); glPopMatrix();

    glPopMatrix();

    // Pintu Kaca Masuk
    glPushMatrix();
    glTranslatef(0, 2.0f, frontZ + 0.1f);
    drawCube(4.0f, 4.0f, 0.2f, C_G3_GELAP); // Kaca gelap
    glPopMatrix();

    // 5. DETAIL KANOPI / SUNSHADE (Lantai 1)
    // Kanopi hitam miring di bawah jendela lantai 1
    glPushMatrix();
    glTranslatef(0, 3.5f, frontZ + 1.0f);
    glRotatef(30, 1, 0, 0); // Miring
    // Kiri
    glPushMatrix(); glTranslatef(-10.0f, 0, 0); drawCube(15.0f, 0.1f, 1.5f, C_G3_GELAP); glPopMatrix();
    // Kanan
    glPushMatrix(); glTranslatef(10.0f, 0, 0); drawCube(15.0f, 0.1f, 1.5f, C_G3_GELAP); glPopMatrix();
    glPopMatrix();

    glPopMatrix(); // End Gedung Belakang
}

void drawGedungBelakang_Memanjang(float posX, float posZ, float rotationY) {
    glPushMatrix();
    glTranslatef(posX, 0, posZ);
    glRotatef(rotationY, 0, 1, 0);

    // DIMENSI BARU: Lebih sempit (W), tapi lebih dalam (D)
    float totalW = 16.0f; // Lebar muka
    float totalH = 9.0f;  // Tinggi
    float totalD = 45.0f; // Panjang ke belakang (Deep)
    float floorH = totalH / 2.0f;

    // 1. BADAN UTAMA (PUTIH)
    glPushMatrix();
    glTranslatef(0, totalH / 2, 0);
    drawCube(totalW, totalH, totalD, C_G3_PUTIH);
    glPopMatrix();

    // 2. ATAP MEMANJANG (LIMASAN)
    // Menggunakan fungsi helper atap yang sama, tapi parameter W dan D disesuaikan
    glPushMatrix();
    glTranslatef(0, totalH, 0);
    drawAtapPanjang(totalW + 2.0f, 4.0f, totalD + 2.0f);
    glPopMatrix();

    // 3. PILAR ORANYE (DI SISI KIRI & KANAN)
    // Looping sekarang berjalan di sumbu Z (dari depan ke belakang)
    int numPillars = 8;
    float startZ = totalD / 2.0f - 2.0f; // Mulai dari depan
    float endZ = -totalD / 2.0f + 2.0f; // Sampai belakang
    float stepZ = (startZ - endZ) / (numPillars - 1);

    for (int i = 0; i < numPillars; i++) {
        float pZ = startZ - i * stepZ;

        // Pilar Sisi Kiri
        glPushMatrix();
        glTranslatef(-totalW / 2.0f, totalH / 2, pZ); // Menempel di dinding kiri
        drawCube(0.8f, totalH, 1.2f, C_G3_ORANYE);
        glPopMatrix();

        // Pilar Sisi Kanan
        glPushMatrix();
        glTranslatef(totalW / 2.0f, totalH / 2, pZ);  // Menempel di dinding kanan
        drawCube(0.8f, totalH, 1.2f, C_G3_ORANYE);
        glPopMatrix();

        // KISI-KISI HITAM (Ventilasi antar pilar)
        // Jika bukan pilar terakhir, gambar kisi-kisi di antaranya
        if (i < numPillars - 1) {
            float midZ = pZ - stepZ / 2.0f;

            // Kisi-kisi Kiri
            glPushMatrix();
            glTranslatef(-totalW / 2.0f - 0.1f, floorH + floorH / 2, midZ);
            for (int k = 0; k < 3; k++) { // 3 Baris ventilasi
                glPushMatrix();
                glTranslatef(0, k * 1.0f - 1.0f, 0);
                drawCube(0.2f, 0.6f, stepZ - 1.5f, C_G3_GELAP);
                glPopMatrix();
            }
            glPopMatrix();

            // Kisi-kisi Kanan
            glPushMatrix();
            glTranslatef(totalW / 2.0f + 0.1f, floorH + floorH / 2, midZ);
            for (int k = 0; k < 3; k++) {
                glPushMatrix();
                glTranslatef(0, k * 1.0f - 1.0f, 0);
                drawCube(0.2f, 0.6f, stepZ - 1.5f, C_G3_GELAP);
                glPopMatrix();
            }
            glPopMatrix();
        }
    }

    // 4. GERBANG DEPAN BIRU (HIGHLIGHT)
    // Posisinya sekarang fix di wajah depan (Front Face)
    float gateW = 8.0f;     // Lebar gerbang proporsional dengan lebar gedung
    float gateH = totalH - 0.5f;
    float gateD = 1.5f;
    float frontFaceZ = totalD / 2.0f;

    glPushMatrix();
    glTranslatef(0, gateH / 2.0f, frontFaceZ + gateD / 2.0f);

    // Tiang Biru Kiri & Kanan Gerbang
    glPushMatrix(); glTranslatef(-gateW / 2 + 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();
    glPushMatrix(); glTranslatef(gateW / 2 - 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();

    // Balok Biru Penghubung Atas
    glPushMatrix(); glTranslatef(0, gateH / 2 - 1.0f, 0); drawCube(gateW, 2.0f, gateD, C_G3_BIRU); glPopMatrix();

    // Balok Biru Tengah (Pemisah Lantai)
    glPushMatrix(); glTranslatef(0, 0, 0); drawCube(gateW, 1.5f, gateD, C_G3_BIRU); glPopMatrix();

    glPopMatrix();

    // Pintu Kaca Masuk (Di belakang gerbang biru)
    glPushMatrix();
    glTranslatef(0, 2.0f, frontFaceZ + 0.1f);
    drawCube(3.5f, 4.0f, 0.2f, C_G3_GELAP);
    glPopMatrix();

    // 5. JENDELA BELAKANG (Agar tidak polos)
    glPushMatrix();
    glTranslatef(0, totalH / 2, -totalD / 2 - 0.1f); // Dinding belakang
    drawCube(4.0f, 6.0f, 0.2f, C_G3_GELAP); // Jendela besar belakang
    glPopMatrix();

    glPopMatrix(); // End Gedung
}

void drawGedungSamping2(float posX, float posZ, float rotationY) {
    glPushMatrix();
    glTranslatef(posX, 0, posZ);
    glRotatef(rotationY + 90.0f, 0, 1, 0);

    float totalW = 40.0f;
    float totalH = 9.0f;
    float totalD = 10.0f;
    float floorH = totalH / 2.0f;

    // 1. BADAN UTAMA (PUTIH)
    glPushMatrix();
    glTranslatef(0, totalH / 2, 0);
    drawCube(totalW, totalH, totalD, C_G3_PUTIH);
    glPopMatrix();

    // 2. ATAP PANJANG
    glPushMatrix();
    glTranslatef(0, totalH, 0);
    drawAtapPanjang(totalW + 2.0f, 4.0f, totalD + 2.0f);
    glPopMatrix();

    // 3. PILAR ORANYE (REPETISI)
    // Kita buat deretan pilar oranye di sepanjang depan gedung
    int numPillars = 8;
    float startX = -totalW / 2 + 2.0f;
    float stepX = (totalW - 4.0f) / (numPillars - 1);
    float frontZ = totalD / 2;

    for (int i = 0; i < numPillars; i++) {
        float px = startX + i * stepX;

        // Lewati bagian tengah (biar tidak nabrak gerbang biru)
        if (px > -4.0f && px < 4.0f) continue;

        glPushMatrix();
        glTranslatef(px, totalH / 2, frontZ + 0.2f); // Sedikit menonjol
        drawCube(1.2f, totalH, 0.5f, C_G3_ORANYE);
        glPopMatrix();

        // KISI-KISI HITAM (Lantai 2 antar pilar)
        // Jika bukan pilar terakhir, gambar kisi-kisi di kanannya
        if (i < numPillars - 1 && !(px > -6.0f && px < 2.0f)) {
            glPushMatrix();
            glTranslatef(px + stepX / 2, floorH + floorH / 2, frontZ + 0.1f);
            // Gambar 3 baris kisi-kisi
            for (int k = 0; k < 3; k++) {
                glPushMatrix();
                glTranslatef(0, k * 1.0f - 1.0f, 0);
                drawCube(stepX - 1.2f, 0.6f, 0.2f, C_G3_GELAP);
                glPopMatrix();
            }
            glPopMatrix();
        }
    }

    // 4. GERBANG TENGAH BIRU (HIGHLIGHT)
    // Kotak biru besar menonjol di tengah
    float gateW = 8.0f;
    float gateH = totalH - 1.0f;
    float gateD = 1.5f;

    glPushMatrix();
    glTranslatef(0, gateH / 2, frontZ + gateD / 2);

    // Tiang Biru Kiri
    glPushMatrix(); glTranslatef(-gateW / 2 + 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();
    // Tiang Biru Kanan
    glPushMatrix(); glTranslatef(gateW / 2 - 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();
    // Balok Biru Atas
    glPushMatrix(); glTranslatef(0, gateH / 2 - 1.0f, 0); drawCube(gateW, 2.0f, gateD, C_G3_BIRU); glPopMatrix();
    // Balok Biru Tengah (Pemisah Lantai 1 & 2)
    glPushMatrix(); glTranslatef(0, 0, 0); drawCube(gateW, 1.5f, gateD, C_G3_BIRU); glPopMatrix();

    glPopMatrix();

    // Pintu Kaca Masuk
    glPushMatrix();
    glTranslatef(0, 2.0f, frontZ + 0.1f);
    drawCube(4.0f, 4.0f, 0.2f, C_G3_GELAP); // Kaca gelap
    glPopMatrix();

    // 5. DETAIL KANOPI / SUNSHADE (Lantai 1)
    // Kanopi hitam miring di bawah jendela lantai 1
    glPushMatrix();
    glTranslatef(0, 3.5f, frontZ + 1.0f);
    glRotatef(30, 1, 0, 0); // Miring
    // Kiri
    glPushMatrix(); glTranslatef(-10.0f, 0, 0); drawCube(15.0f, 0.1f, 1.5f, C_G3_GELAP); glPopMatrix();
    // Kanan
    glPushMatrix(); glTranslatef(10.0f, 0, 0); drawCube(15.0f, 0.1f, 1.5f, C_G3_GELAP); glPopMatrix();
    glPopMatrix();

    glPopMatrix(); // End Gedung Belakang
}

void drawGedungBelakang_Memanjang1(float posX, float posZ, float rotationY) {
    glPushMatrix();
    glTranslatef(posX, 0, posZ);
    glRotatef(rotationY + 90.0f, 0, 1, 0);

    // DIMENSI BARU: Lebih sempit (W), tapi lebih dalam (D)
    float totalW = 16.0f; // Lebar muka
    float totalH = 9.0f;  // Tinggi
    float totalD = 45.0f; // Panjang ke belakang (Deep)
    float floorH = totalH / 2.0f;

    // 1. BADAN UTAMA (PUTIH)
    glPushMatrix();
    glTranslatef(0, totalH / 2, 0);
    drawCube(totalW, totalH, totalD, C_G3_PUTIH);
    glPopMatrix();

    // 2. ATAP MEMANJANG (LIMASAN)
    // Menggunakan fungsi helper atap yang sama, tapi parameter W dan D disesuaikan
    glPushMatrix();
    glTranslatef(0, totalH, 0);
    drawAtapPanjang(totalW + 2.0f, 4.0f, totalD + 2.0f);
    glPopMatrix();

    // 3. PILAR ORANYE (DI SISI KIRI & KANAN)
    // Looping sekarang berjalan di sumbu Z (dari depan ke belakang)
    int numPillars = 8;
    float startZ = totalD / 2.0f - 2.0f; // Mulai dari depan
    float endZ = -totalD / 2.0f + 2.0f; // Sampai belakang
    float stepZ = (startZ - endZ) / (numPillars - 1);

    for (int i = 0; i < numPillars; i++) {
        float pZ = startZ - i * stepZ;

        // Pilar Sisi Kiri
        glPushMatrix();
        glTranslatef(-totalW / 2.0f, totalH / 2, pZ); // Menempel di dinding kiri
        drawCube(0.8f, totalH, 1.2f, C_G3_ORANYE);
        glPopMatrix();

        // Pilar Sisi Kanan
        glPushMatrix();
        glTranslatef(totalW / 2.0f, totalH / 2, pZ);  // Menempel di dinding kanan
        drawCube(0.8f, totalH, 1.2f, C_G3_ORANYE);
        glPopMatrix();

        // KISI-KISI HITAM (Ventilasi antar pilar)
        // Jika bukan pilar terakhir, gambar kisi-kisi di antaranya
        if (i < numPillars - 1) {
            float midZ = pZ - stepZ / 2.0f;

            // Kisi-kisi Kiri
            glPushMatrix();
            glTranslatef(-totalW / 2.0f - 0.1f, floorH + floorH / 2, midZ);
            for (int k = 0; k < 3; k++) { // 3 Baris ventilasi
                glPushMatrix();
                glTranslatef(0, k * 1.0f - 1.0f, 0);
                drawCube(0.2f, 0.6f, stepZ - 1.5f, C_G3_GELAP);
                glPopMatrix();
            }
            glPopMatrix();

            // Kisi-kisi Kanan
            glPushMatrix();
            glTranslatef(totalW / 2.0f + 0.1f, floorH + floorH / 2, midZ);
            for (int k = 0; k < 3; k++) {
                glPushMatrix();
                glTranslatef(0, k * 1.0f - 1.0f, 0);
                drawCube(0.2f, 0.6f, stepZ - 1.5f, C_G3_GELAP);
                glPopMatrix();
            }
            glPopMatrix();
        }
    }

    // 4. GERBANG DEPAN BIRU (HIGHLIGHT)
    // Posisinya sekarang fix di wajah depan (Front Face)
    float gateW = 8.0f;     // Lebar gerbang proporsional dengan lebar gedung
    float gateH = totalH - 0.5f;
    float gateD = 1.5f;
    float frontFaceZ = totalD / 2.0f;

    glPushMatrix();
    glTranslatef(0, gateH / 2.0f, frontFaceZ + gateD / 2.0f);

    // Tiang Biru Kiri & Kanan Gerbang
    glPushMatrix(); glTranslatef(-gateW / 2 + 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();
    glPushMatrix(); glTranslatef(gateW / 2 - 1.0f, 0, 0); drawCube(2.0f, gateH, gateD, C_G3_BIRU); glPopMatrix();

    // Balok Biru Penghubung Atas
    glPushMatrix(); glTranslatef(0, gateH / 2 - 1.0f, 0); drawCube(gateW, 2.0f, gateD, C_G3_BIRU); glPopMatrix();

    // Balok Biru Tengah (Pemisah Lantai)
    glPushMatrix(); glTranslatef(0, 0, 0); drawCube(gateW, 1.5f, gateD, C_G3_BIRU); glPopMatrix();

    glPopMatrix();

    // Pintu Kaca Masuk (Di belakang gerbang biru)
    glPushMatrix();
    glTranslatef(0, 2.0f, frontFaceZ + 0.1f);
    drawCube(3.5f, 4.0f, 0.2f, C_G3_GELAP);
    glPopMatrix();

    // 5. JENDELA BELAKANG (Agar tidak polos)
    glPushMatrix();
    glTranslatef(0, totalH / 2, -totalD / 2 - 0.1f); // Dinding belakang
    drawCube(4.0f, 6.0f, 0.2f, C_G3_GELAP); // Jendela besar belakang
    glPopMatrix();

    glPopMatrix(); // End Gedung
}

// --- BOILERPLATE GLUT (Display, Reshape, Input) ---
// --- TAMBAHAN BARU: JALAN RAYA & POHON ---

// Palet Warna Tambahan
const float C_ASPAL[3] = { 0.2f, 0.2f, 0.2f };
const float C_MARKA[3] = { 0.9f, 0.9f, 0.9f };
const float C_PAVING[3] = { 0.6f, 0.6f, 0.6f };
const float C_BATANG[3] = { 0.5f, 0.35f, 0.05f };
const float C_DAUN[3] = { 0.1f, 0.6f, 0.1f };

// Fungsi Helper Gambar Pohon
void drawPohonSimpel(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    // Batang
    drawCylinder(0.5f, 0.5f, 4.0f, C_BATANG); // Fungsi drawCylinder sudah ada di kode Anda
    // Daun (Tumpukan Kerucut)
    glColor3fv(C_DAUN);
    glPushMatrix(); glTranslatef(0, 3.0f, 0); glRotatef(-90, 1, 0, 0); glutSolidCone(2.5f, 4.0f, 10, 1); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 5.0f, 0); glRotatef(-90, 1, 0, 0); glutSolidCone(2.0f, 3.5f, 10, 1); glPopMatrix();
    glPopMatrix();
}

// Fungsi Menggambar Seluruh Jalan & Lingkungan
void drawJalanRayaDanPohon() {
    // 1. JALAN RAYA UTAMA (Di depan Tulisan)
    // Posisi Z = 45 (Di depan teks yang ada di Z=35)
    glPushMatrix();
    glTranslatef(0, 0.05f, 45.0f);
    drawCube(300.0f, 0.1f, 12.0f, C_ASPAL); // Jalan Aspal Memanjang Kiri-Kanan
    glPopMatrix();

    // Marka Jalan Putus-putus
    for (float x = -140; x < 140; x += 10) {
        glPushMatrix();
        glTranslatef(x, 0.06f, 45.0f);
        drawCube(4.0f, 0.11f, 0.5f, C_MARKA);
        glPopMatrix();
    }

    // 2. JALAN PENGHUBUNG (Paving Block ke Gedung-gedung)

    // A. Jalan Tengah (Ke Gedung Utama)
    glPushMatrix();
    glTranslatef(0, 0.05f, 25.0f); // Dari jalan raya ke teras gedung utama
    drawCube(8.0f, 0.1f, 40.0f, C_PAVING);
    glPopMatrix();

    // B. Jalan ke Kanan (Ke Gedung K10)
    glPushMatrix();
    glTranslatef(40.0f, 0.05f, 10.0f); // Memanjang ke belakang kanan
    drawCube(6.0f, 0.1f, 80.0f, C_PAVING);
    glPopMatrix();
    // Sambungan dari tengah ke kanan
    glPushMatrix();
    glTranslatef(20.0f, 0.05f, 35.0f);
    drawCube(40.0f, 0.1f, 6.0f, C_PAVING);
    glPopMatrix();

    // C. Jalan ke Kiri (Ke Gedung Samping)
    glPushMatrix();
    glTranslatef(-40.0f, 0.05f, 10.0f); // Memanjang ke belakang kiri
    drawCube(6.0f, 0.1f, 80.0f, C_PAVING);
    glPopMatrix();
    // Sambungan dari tengah ke kiri
    glPushMatrix();
    glTranslatef(-20.0f, 0.05f, 35.0f);
    drawCube(40.0f, 0.1f, 6.0f, C_PAVING);
    glPopMatrix();

    // 3. PEPOHONAN (Hiasan)
    // Deretan pohon di seberang jalan raya
    for (float x = -80; x <= 80; x += 30) {
        drawPohonSimpel(x, 55.0f);
    }

    // Pohon di taman depan gedung utama
    drawPohonSimpel(-15.0f, 20.0f);
    drawPohonSimpel(15.0f, 20.0f);

    // Pohon di sekitar gedung samping/belakang
    drawPohonSimpel(55.0f, -20.0f);
    drawPohonSimpel(-55.0f, -20.0f);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    drawJalanRayaDanPohon();
    // Setup Kamera
    gluLookAt(0.0, 10.0, zoom,  // Posisi Mata (sedikit naik)
        0.0, 5.0, 0.0,   // Titik yang dilihat (tengah gedung)
        0.0, 1.0, 0.0);  // Vektor Atas

    glRotatef(angleX, 1.0f, 0.0f, 0.0f); // Rotasi vertikal (orbit)
    glRotatef(angleY, 0.0f, 1.0f, 0.0f); // Rotasi horizontal (orbit)

    // Setup Pencahayaan Sederhana
    GLfloat lightPos[] = { 50.0f, 100.0f, 100.0f, 1.0f }; // Cahaya dari kanan atas depan
    GLfloat lightAmbient[] = { 0.4f, 0.4f, 0.4f, 1.0f };
    GLfloat lightDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);

    // PANGGIL FUNGSI GEDUNG UTAMA
    drawGedungVokasiFinal();
    drawTextFakultasVokasi(-26.0f, 0.5f, 35.0f, 1.0f);
    drawGedungK10(55.0f, 0.0f, 0.0f);
    drawGedungBelakang(45.0f, -75.0f, 0.0f);
    drawGedungSamping(-45.0f, -65.0f, 0.0f);
    drawGedungBelakang_Memanjang(65.0f, -35.0f, 0.0f);
    drawGedungSamping2(-45.0f, -10.0f, 0.0f);
    drawGedungBelakang_Memanjang1(0.0f, -65.0f, 0.0f);

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = (float)w / h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, ratio, 1.0f, 500.0f);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        // --- ZOOM IN (Maju) ---
    case 'w':
    case 'W':
        zoom -= 2.0f;
        if (zoom < 5.0f) zoom = 5.0f; // Batas minimum (agar tidak tembus gedung)
        break;

        // --- ZOOM OUT (Mundur) ---
    case 's':
    case 'S':
        zoom += 2.0f;
        if (zoom > 300.0f) zoom = 300.0f; // Batas maksimum (agar tidak terlalu jauh)
        break;

        // --- RESET KAMERA (Tombol Spasi) ---
        // Berguna jika posisi kamera jadi aneh/hilang
    case ' ':
        zoom = 120.0f;   // Reset zoom ke default
        angleX = 15.0f;  // Reset sudut X
        angleY = -15.0f; // Reset sudut Y
        break;

        // --- KELUAR PROGRAM (Tombol ESC) ---
    case 27:
        exit(0);
        break;
    }

    // Meminta layar digambar ulang setelah ada input
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT: angleY -= 5.0f; break;
    case GLUT_KEY_RIGHT: angleY += 5.0f; break;
    case GLUT_KEY_UP: angleX -= 5.0f; break;
    case GLUT_KEY_DOWN: angleX += 5.0f; break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("Gedung Utama Vokasi - OpenGL GLUT");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL); // Agar glColor mempengaruhi pencahayaan
    glEnable(GL_NORMALIZE);      // Penting saat menggunakan glScalef dengan lighting
    glShadeModel(GL_SMOOTH);

    // Warna background langit gelap seperti di gambar
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    std::cout << "Kontrol:\nArrow Keys: Putar Kamera\nW/S: Zoom In/Out\nESC: Keluar" << std::endl;

    glutMainLoop();
    return 0;
}