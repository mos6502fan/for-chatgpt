import tempfile,unittest
from pathlib import Path
from jsonfmt import format_json
from dupefind import find_duplicates
class ToolsTests(unittest.TestCase):
 def test_json_sort(self):
  self.assertEqual(format_json('{"z":1,"a":2}',sort_keys=True),'{\n  "a": 2,\n  "z": 1\n}\n')
 def test_unicode(self):self.assertIn("Привет",format_json('{"x":"Привет"}'))
 def test_duplicate_hashes(self):
  with tempfile.TemporaryDirectory() as d:
   root=Path(d);(root/"a").write_bytes(b"same");(root/"b").write_bytes(b"same");(root/"c").write_bytes(b"other")
   self.assertEqual({p.name for p in find_duplicates(root)[0]},{"a","b"})
if __name__=="__main__":unittest.main()
