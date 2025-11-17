import express from "express";
import mongoose from "mongoose";
import cors from "cors";

const app = express();
app.use(express.json());
app.use(cors());

// Usa variable de entorno si existe, si no, usa localhost hacia Docker
const MONGO_URL = "mongodb://localhost:27017/telemetry";


mongoose
  .connect(MONGO_URL)
  .then(() => console.log("MongoDB conectado"))
  .catch((err) => console.error("Error Mongo:", err));

const TelemetrySchema = new mongoose.Schema({
  temperature: Number,
  humidity: Number,
  timestamp: String,
});

const Telemetry = mongoose.model("Telemetry", TelemetrySchema);

app.post("/api/telemetry", async (req, res) => {
  try {
    const saved = await Telemetry.create(req.body);
    res.json({ ok: true, saved });
  } catch (err) {
    res.status(500).json({ error: err.toString() });
  }
});

app.get("/api/telemetry", async (req, res) => {
  res.json(await Telemetry.find().sort({ timestamp: -1 }).limit(100));
});

app.listen(3000, () => console.log("Backend corriendo en puerto 3000"));
