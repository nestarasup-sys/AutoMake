import json
import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from automake_import import load_script, make_project, write_project, ImportErrorAutoMake
BASE = Path(__file__).resolve().parents[1]

class ImporterTests(unittest.TestCase):
    def setUp(self):
        self.sample = load_script(BASE / "examples" / "peixes-desaparecidos.json")

    def test_missing_media_preserved(self):
        result = make_project(self.sample, [])
        self.assertEqual(len(result["clips"]), 4)
        self.assertEqual(len(result["warnings"]), 3)
        self.assertEqual({c['id']: c['status'] for c in result['clips']},
                         {'river':'missing', 'fish':'missing', 'caption':'ready', '__narration__':'missing'})
        self.assertEqual(next(x for x in result['clips'] if x['id']=='fish')['timelineStartFrame'], 30)

    def test_found_media(self):
        with tempfile.TemporaryDirectory() as tmp:
            Path(tmp, "rio.mp4").write_bytes(b"test")
            result = make_project(self.sample, [tmp])
            self.assertEqual(result['clips'][0]['status'], 'ready')
            self.assertEqual(len(result['warnings']), 2)

    def test_no_parent_escape(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp, 'evil.json')
            self.sample['assets'][0]['fileName'] = '../secret.wav'
            path.write_text(json.dumps(self.sample), encoding='utf-8')
            with self.assertRaises(ImportErrorAutoMake): load_script(path)

    def test_duplicate_assets(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp, 'bad.json')
            self.sample['assets'][1]['id'] = self.sample['assets'][0]['id']
            path.write_text(json.dumps(self.sample), encoding='utf-8')
            with self.assertRaises(ImportErrorAutoMake): load_script(path)

    def test_end_to_end_saved(self):
        with tempfile.TemporaryDirectory() as tmp:
            path, project = write_project(BASE/'examples'/'peixes-desaparecidos.json', Path(tmp)/'project', [])
            reloaded = json.loads(path.read_text(encoding='utf-8'))
            self.assertEqual(reloaded['clips'], project['clips'])
            self.assertTrue((path.parent/'input'/'automake-script.json').is_file())
            self.assertTrue((path.parent/'renders').is_dir())

    def test_existing_project_is_never_overwritten(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / "project"
            source = BASE / "examples" / "peixes-desaparecidos.json"
            target, _ = write_project(source, root, [])
            before = target.read_bytes()
            with self.assertRaises(ImportErrorAutoMake):
                write_project(source, root, [])
            self.assertEqual(target.read_bytes(), before)

    def test_nonempty_destination_is_refused(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            sentinel = root / "keep.txt"
            sentinel.write_text("preserve", encoding="utf-8")
            with self.assertRaises(ImportErrorAutoMake):
                write_project(BASE / "examples" / "peixes-desaparecidos.json", root, [])
            self.assertEqual(sentinel.read_text(encoding="utf-8"), "preserve")
            self.assertFalse((root / "project.automake.json").exists())

    def test_duplicate_scene_ids_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.sample['scenes'].append(self.sample['scenes'][0].copy())
            path = Path(tmp, 'bad.json')
            path.write_text(json.dumps(self.sample), encoding='utf-8')
            with self.assertRaises(ImportErrorAutoMake): load_script(path)

    def test_mismatched_media_type_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.sample['scenes'][0]['elements'][0]['assetId'] = 'fish01'
            path = Path(tmp, 'bad.json')
            path.write_text(json.dumps(self.sample), encoding='utf-8')
            with self.assertRaises(ImportErrorAutoMake): load_script(path)

    def test_symlink_outside_media_directory_not_resolved(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp, 'allowed')
            base.mkdir()
            outside = Path(tmp, 'outside.mp4')
            outside.write_bytes(b'secret')
            try:
                Path(base, 'rio.mp4').symlink_to(outside)
            except (OSError, NotImplementedError):
                self.skipTest('Symlink indisponível nesta plataforma')
            result = make_project(self.sample, [base])
            self.assertEqual(result['clips'][0]['status'], 'missing')

    def test_missing_reference_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.sample['scenes'][0]['elements'][0]['assetId'] = 'unknown'
            path = Path(tmp, 'bad.json')
            path.write_text(json.dumps(self.sample), encoding='utf-8')
            with self.assertRaises(ImportErrorAutoMake): load_script(path)

if __name__ == '__main__': unittest.main()
