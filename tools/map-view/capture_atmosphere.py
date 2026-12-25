"""Run in qrenderdoc --python with S8_BATTLE_CAPTURE pointing at slot 49, frame 4454.

Write GPU-generated inputs next to the capture for prepare_environment.py.
"""
import os
from pathlib import Path
import renderdoc as rd


def extract():
    path = Path(os.environ['S8_BATTLE_CAPTURE']).resolve()
    capture = rd.OpenCaptureFile()
    try:
        result = capture.OpenFile(str(path), '', None)
        if result != rd.ResultCode.Succeeded:
            raise RuntimeError(str(result))
        result, replay = capture.OpenCapture(rd.ReplayOptions(), None)
        if result != rd.ResultCode.Succeeded:
            raise RuntimeError(str(result))

        try:
            textures = {str(t.resourceId): t for t in replay.GetTextures()}
            for event, shader, texture, name in [(4076,11169,50220,'fog-50220.raw'),
                                                 (4589,42813,46438,'fog-46438.raw'),
                                                 (5175,49867,49910,'exposure-49910.raw')]:
                replay.SetFrameEvent(event, False)
                if str(replay.GetPipelineState().GetShader(rd.ShaderStage.Pixel)) != f'ResourceId::{shader}':
                    raise ValueError('Unexpected battle frame or shader')
                rid = textures[f'ResourceId::{texture}'].resourceId
                data = replay.GetTextureData(rid, rd.Subresource())
                path.with_name(name).write_bytes(bytes(data))
        finally:
            replay.Shutdown()
    finally:
        capture.Shutdown()


# qrenderdoc executes batch scripts in its own module and retains its UI event
# loop after the controller closes.
try:
    extract()
except Exception:
    import traceback

    traceback.print_exc()
    os._exit(1)

os._exit(0)
