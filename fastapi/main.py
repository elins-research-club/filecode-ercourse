from fastapi import FastAPI, Body
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
import uvicorn
from typing import Dict, Any

# -------------------------------------------------------------------
#  INISIALISASI APLIKASI
# -------------------------------------------------------------------

app = FastAPI(
    title="API Server PKM Pelatihan IoT",
    description="Satu API Server untuk mengelola 5 Proyek IoT.",
    version="1.0.0"
)

# -------------------------------------------------------------------
#  KONFIGURASI CORS (PENTING!)
# -------------------------------------------------------------------
# Ini mengizinkan file HTML (Frontend) untuk mengakses API ini
# dari domain/file yang berbeda.
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],  # Mengizinkan semua asal
    allow_credentials=True,
    allow_methods=["*"],  # Mengizinkan semua metode (GET, POST, dll)
    allow_headers=["*"],  # Mengizinkan semua header
)

# -------------------------------------------------------------------
#  "DATABASE" GLOBAL (Penyimpanan Status di Memori)
# -------------------------------------------------------------------
# Kita gunakan satu dictionary Python untuk menyimpan
# status terakhir dari semua perangkat.

global_state = {
    # Proyek 1: Kontrol Lampu
    "lampu": {
        "status": "MATI",       # Dilaporkan oleh ESP32
        "perintah": "IDLE"    # Diatur oleh Web, dibaca oleh ESP32
    },
    
    # Proyek 2: Monitoring Suhu
    "ruangan": {
        "suhu": 0.0,
        "kelembaban": 0.0
    },
    
    # Proyek 3: Penyiram Tanaman
    "tanaman": {
        "status_tanah": "Belum Diketahui",
        "nilai_sensor": 0,
        "perintah_siram": "IDLE"
    },
    
    # Proyek 4: Detektor Gerakan
    "keamanan": {
        "status": "Aman"
    },
    
    # Proyek 5: Tempat Sampah Pintar
    "sampah": {
        "status": "Kosong",
        "jarak_cm": 99,
        "perintah_buka": "IDLE"
    }
}

# -------------------------------------------------------------------
#  MODEL DATA (Validasi Tipe Data)
# -------------------------------------------------------------------
# Ini membantu FastAPI memastikan data yang dikirim (POST)
# sesuai format yang kita harapkan.

class StatusUpdate(BaseModel):
    status: str

class SensorSuhuData(BaseModel):
    suhu: float
    kelembaban: float

class SensorTanahData(BaseModel):
    status_tanah: str
    nilai_sensor: int

class SensorSampahData(BaseModel):
    status: str
    jarak_cm: int

# -------------------------------------------------------------------
#  PROYEK 1: KONTROL LAMPU (Ide Proyek No. 2)
# -------------------------------------------------------------------

@app.get("/lampu/status", tags=["Proyek 1: Lampu"])
async def get_status_lampu():
    """[UNTUK WEB] Dapatkan status terakhir lampu."""
    return {"status": global_state["lampu"]["status"]}

@app.post("/lampu/perintah/{perintah_baru}", tags=["Proyek 1: Lampu"])
async def set_perintah_lampu(perintah_baru: str):
    """[UNTUK WEB] Kirim perintah baru (ON atau OFF)."""
    if perintah_baru.upper() in ["ON", "OFF"]:
        global_state["lampu"]["perintah"] = perintah_baru.upper()
        return {"message": f"Perintah {perintah_baru.upper()} telah diatur"}
    return {"message": "Perintah tidak valid"}

@app.get("/lampu/get-perintah", tags=["Proyek 1: Lampu"])
async def get_perintah_lampu_esp32():
    """[UNTUK ESP32] Ambil perintah baru."""
    perintah = global_state["lampu"]["perintah"]
    global_state["lampu"]["perintah"] = "IDLE"  # Reset setelah diambil
    return {"perintah": perintah}

@app.post("/lampu/update-status", tags=["Proyek 1: Lampu"])
async def update_status_lampu_esp32(data: StatusUpdate):
    """[UNTUK ESP32] Lapor status baru setelah eksekusi."""
    global_state["lampu"]["status"] = data.status.upper()
    return {"message": "Status lampu diperbarui"}

# -------------------------------------------------------------------
#  PROYEK 2: MONITORING SUHU & KELEMBABAN (Ide Proyek No. 1)
# -------------------------------------------------------------------

@app.get("/ruangan/data", tags=["Proyek 2: Suhu"])
async def get_data_ruangan():
    """[UNTUK WEB] Dapatkan data sensor suhu & kelembaban."""
    return global_state["ruangan"]

@app.post("/ruangan/update-data", tags=["Proyek 2: Suhu"])
async def update_data_ruangan_esp32(data: SensorSuhuData):
    """[UNTUK ESP32] Kirim data sensor baru."""
    global_state["ruangan"]["suhu"] = data.suhu
    global_state["ruangan"]["kelembaban"] = data.kelembaban
    return {"message": "Data sensor ruangan diterima"}

# -------------------------------------------------------------------
#  PROYEK 3: PENYIRAM TANAMAN (Ide Proyek No. 3)
# -------------------------------------------------------------------

@app.get("/tanaman/data", tags=["Proyek 3: Tanaman"])
async def get_data_tanaman():
    """[UNTUK WEB] Dapatkan data sensor kelembaban tanah."""
    return global_state["tanaman"]

@app.post("/tanaman/update-data", tags=["Proyek 3: Tanaman"])
async def update_data_tanaman_esp32(data: SensorTanahData):
    """[UNTUK ESP32] Kirim data sensor tanah baru."""
    global_state["tanaman"]["status_tanah"] = data.status_tanah
    global_state["tanaman"]["nilai_sensor"] = data.nilai_sensor
    return {"message": "Data sensor tanah diterima"}

@app.post("/tanaman/siram", tags=["Proyek 3: Tanaman"])
async def set_perintah_siram():
    """[UNTUK WEB] Kirim perintah untuk menyiram."""
    global_state["tanaman"]["perintah_siram"] = "SIRAM"
    return {"message": "Perintah SIRAM telah diatur"}

@app.get("/tanaman/get-perintah", tags=["Proyek 3: Tanaman"])
async def get_perintah_siram_esp32():
    """[UNTUK ESP32] Ambil perintah siram."""
    perintah = global_state["tanaman"]["perintah_siram"]
    global_state["tanaman"]["perintah_siram"] = "IDLE"  # Reset
    return {"perintah": perintah}

# -------------------------------------------------------------------
#  PROYEK 4: DETEKTOR GERAKAN (Ide Proyek No. 4)
# -------------------------------------------------------------------

@app.get("/keamanan/status", tags=["Proyek 4: Keamanan"])
async def get_status_keamanan():
    """[UNTUK WEB] Dapatkan status deteksi gerakan."""
    return global_state["keamanan"]

@app.post("/keamanan/update-status", tags=["Proyek 4: Keamanan"])
async def update_status_keamanan_esp32(data: StatusUpdate):
    """[UNTUK ESP32] Kirim status gerakan (Aman / ADA GERAKAN!)."""
    global_state["keamanan"]["status"] = data.status
    return {"message": "Status keamanan diterima"}

# -------------------------------------------------------------------
#  PROYEK 5: TEMPAT SAMPAH PINTAR (Ide Proyek No. 8)
# -------------------------------------------------------------------

@app.get("/sampah/data", tags=["Proyek 5: Sampah"])
async def get_data_sampah():
    """[UNTUK WEB] Dapatkan data sensor jarak/status tempat sampah."""
    return global_state["sampah"]

@app.post("/sampah/update-data", tags=["Proyek 5: Sampah"])
async def update_data_sampah_esp32(data: SensorSampahData):
    """[UNTUK ESP32] Kirim data sensor jarak/status baru."""
    global_state["sampah"]["status"] = data.status
    global_state["sampah"]["jarak_cm"] = data.jarak_cm
    return {"message": "Data sensor sampah diterima"}

@app.post("/sampah/buka", tags=["Proyek 5: Sampah"])
async def set_perintah_buka_sampah():
    """[UNTUK WEB] Kirim perintah untuk membuka tutup sampah."""
    global_state["sampah"]["perintah_buka"] = "BUKA"
    return {"message": "Perintah BUKA telah diatur"}

@app.get("/sampah/get-perintah", tags=["Proyek 5: Sampah"])
async def get_perintah_buka_sampah_esp32():
    """[UNTUK ESP32] Ambil perintah buka tutup."""
    perintah = global_state["sampah"]["perintah_buka"]
    global_state["sampah"]["perintah_buka"] = "IDLE"  # Reset
    return {"perintah": perintah}

# -------------------------------------------------------------------
#  ROOT ENDPOINT (Halaman Utama)
# -------------------------------------------------------------------

@app.get("/", tags=["Root"])
async def root():
    """Halaman selamat datang API."""
    return {
        "message": "Selamat Datang di API Server PKM IoT!",
        "docs_url": "/docs", # Arahkan ke dokumentasi otomatis
        "current_state": global_state
    }

# -------------------------------------------------------------------
#  MENJALANKAN SERVER
# -------------------------------------------------------------------
if __name__ == "__main__":
    print("Menjalankan server FastAPI di http://0.0.0.0:8000")
    print("Akses dokumentasi interaktif di http://127.0.0.1:8000/docs")
    uvicorn.run(app, host="0.0.0.0", port=8000)