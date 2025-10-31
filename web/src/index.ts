const canvas = document.getElementById('canvas') as HTMLCanvasElement;
const fpsEl = document.getElementById('fps')!;
const resEl = document.getElementById('res')!;
const ctx = canvas.getContext('2d')!;

// Replace this with a real base64 image exported from Android run (PNG).
const base64Image = "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAQAAAC1HAwCAAAAC0lEQVR4nGNgYAAAAAMAASsJTYQAAAAASUVORK5CYII=";

const img = new Image();
img.onload = () => {
  canvas.width = img.width;
  canvas.height = img.height;
  resEl.textContent = `${img.width}x${img.height}`;
  let last = performance.now();
  let frames = 0;

  function draw() {
    ctx.drawImage(img, 0, 0);
    frames++;
    const now = performance.now();
    if (now - last >= 1000) {
      fpsEl.textContent = (frames / ((now - last) / 1000)).toFixed(1);
      frames = 0;
      last = now;
    }
    requestAnimationFrame(draw);
  }
  draw();
};
img.src = base64Image;