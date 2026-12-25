"""Exercise the one-shot picker against a real GTK radio group on a private bus."""
from pathlib import Path
s=Path('test204.py').read_text()
s=s.replace("for name in ['Фонарь'", "g=None\nfor name in ['Фонарь'").replace("b=Gtk.CheckButton(label=name);box.add(b)","b=Gtk.RadioButton.new_with_label_from_widget(g,name);g=b;box.add(b)")
s=s.replace('write(b.get_label())','write(b.get_label()) if b.get_active() else None')
s=s.replace('    assert len(bs)==4','''    assert len(bs)==3
    assert all('вместо «Фонарь»' in b.get_label() for b in bs)
    assert 'Выбрать «Маяк»' in bs[1].get_label()''')
s=s.replace("    bs[2].set_active(True)","    bs[1].set_active(True)").replace("    bs[3].set_active(True)","").replace("    assert not bs[1].get_sensitive()","").replace("    if os.getenv('CASE')!='third':bs[3].set_active(False)","")
s=s.replace(",('third',b'B3')","")
s=s.replace(" ax203.grant(identity[0],press=True,seconds=30)", """ ax203.grant(identity[0],press=True,seconds=30)
 try:target203(0)
 except ValueError:pass
 else:raise AssertionError('Current radio was offered')
 assert target203(1)[4][1][1]=='Фонарь'
 saved208=targets.pop()
 try:target203(1)
 except ValueError:pass
 else:raise AssertionError('Incomplete group')
 targets.append(saved208)""")
exec(s)
