import asyncio
import json
import os
import hashlib
from fastapi import FastAPI, HTTPException, Query
from fastapi.middleware.cors import CORSMiddleware
from fastapi.responses import FileResponse
from fastapi.staticfiles import StaticFiles

app = FastAPI(title="MatrixLens API")

# CORS — allow frontend to call from any origin
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_methods=["*"],
    allow_headers=["*"],
)

# In-memory result cache to avoid re-running the binary with the same params
_cache: dict[str, dict] = {}

# Paths
BINARY_PATH = os.path.abspath(os.path.join(os.path.dirname(__file__), "../../bin/matrix_lens"))
UI_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), "../ui"))


@app.get("/benchmark")
async def run_hpc_benchmark(
    size: int = Query(512, ge=128, le=2048),
    tile: int = Query(32, ge=8, le=256),
    cache: int = Query(32, ge=8, le=512),
    assoc: int = Query(8, ge=1, le=16),
):
    if not os.path.exists(BINARY_PATH):
        raise HTTPException(
            status_code=500,
            detail="HPC Binary not found. Please run 'make' in the root directory.",
        )

    # Check cache
    cache_key = hashlib.md5(f"{size}-{tile}-{cache}-{assoc}".encode()).hexdigest()
    if cache_key in _cache:
        return _cache[cache_key]

    try:
        # Async subprocess execution — non-blocking
        proc = await asyncio.create_subprocess_exec(
            BINARY_PATH, str(size), str(tile), str(cache), str(assoc),
            stdout=asyncio.subprocess.PIPE,
            stderr=asyncio.subprocess.PIPE,
        )
        stdout, stderr = await proc.communicate()

        if proc.returncode != 0:
            raise HTTPException(status_code=500, detail=f"Runtime Error: {stderr.decode()}")

        result = json.loads(stdout.decode())
        _cache[cache_key] = result
        return result

    except json.JSONDecodeError:
        raise HTTPException(status_code=500, detail="Invalid output format from Engine")


# Serve frontend
@app.get("/")
async def serve_index():
    return FileResponse(os.path.join(UI_DIR, "index.html"))


# Static assets (CSS, JS, images) if needed in the future
app.mount("/static", StaticFiles(directory=UI_DIR), name="static")


if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="127.0.0.1", port=8000)