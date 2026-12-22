"""Draw the actual 4×4 keypad wiring diagram."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
WIDTH, HEIGHT = 1800, 1255
INK, GRID, ROW, COL, POWER = '#173243', '#dce4e4', '#a74721', '#1267a0', '#b72e43'


def font(size, bold=False):
    win_font = Path('C:/Windows/Fonts') / ('arialbd.ttf' if bold else 'arial.ttf')
    return ImageFont.truetype(str(win_font) if win_font.exists() else
                              ('DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf'), size)


def main():
    image = Image.new('RGB', (WIDTH, HEIGHT), 'white')
    draw = ImageDraw.Draw(image)

    def text(x, y, value, size=28, fill=INK, bold=False, anchor='la'):
        draw.text((x, y), value, font=font(size, bold), fill=fill, anchor=anchor)

    def line(points, fill=INK, width=5):
        draw.line(points, fill=fill, width=width)

    def dot(x, y, fill=INK):
        draw.ellipse((x-6, y-6, x+6, y+6), fill=fill)

    def switch(x, y):
        line([(x, y), (x+50, y)])
        draw.ellipse((x+44, y-6, x+56, y+6), outline=INK, width=3, fill='white')
        draw.ellipse((x+79, y-6, x+91, y+6), outline=INK, width=3, fill='white')
        line([(x+50, y-4), (x+83, y-29)], width=4)
        line([(x+91, y), (x+123, y)])
        draw.polygon([(x+123, y-15), (x+123, y+15), (x+151, y)], fill=INK)
        line([(x+153, y-17), (x+153, y+17)], width=5)
        line([(x+153, y), (x+213, y)])

    text(55, 24, 'Cableado real del teclado de la caja registradora', 43, bold=True)
    text(55, 78, 'Waveshare ESP32-C6-Touch-LCD-1.9 · 4 filas × 4 columnas · 15 pulsadores', 27, '#526671')
    xs = [355, 705, 1055, 1405]
    ys = [410, 575, 740, 905]
    text(55, 142, '3V3 · J4 pin 5', 30, POWER, True)
    line([(280, 170), (xs[-1], 170)], POWER)
    for i, x in enumerate(xs):
        dot(x, 170, POWER)
        line([(x, 170), (x, 205)], POWER)
        draw.rectangle((x-12, 205, x+12, 247), outline=INK, width=3, fill='white')
        line([(x, 247), (x, 945)], COL)
        text(x+24, 207, '10 kΩ', 24)
        text(x+24, 265, f'C{i+1} · EXIO{i+4}', 27, COL, True)
        text(x+24, 298, f'J4 pin {[16,17,19,20][i]}', 23, COL)
    mapping = [('1','2','3','Cereales'), ('4','5','6','Fruta'),
               ('7','8','9','Panadería'), ('0','', 'TOTAL','Leche*')]
    for i, y in enumerate(ys):
        text(55, y-25, f'F{i+1} · EXIO{i}', 29, ROW, True)
        text(55, y+10, f'J4 pin {[10,12,14,15][i]}', 24, ROW)
        line([(280,y), (1735,y)], ROW)
        for j, x in enumerate(xs):
            # White gap plus blue arc: vertical column crosses the row without contact.
            draw.rectangle((x-12,y-13,x+12,y+13), fill='white')
            line([(x-13,y), (x+13,y)], ROW)
            draw.arc((x-12,y-14,x+12,y+14), -90, 90, COL, width=5)
            line([(x,y-24),(x,y-14)], COL)
            line([(x,y+14),(x,y+24)], COL)
            label = mapping[i][j]
            if not label:
                text(x+55,y-68,'Sin pulsador',24,'#74828b')
                continue
            branch_y=y-59
            dot(x,branch_y,COL)
            switch(x,branch_y)
            line([(x+213,branch_y),(x+245,branch_y),(x+245,y)])
            dot(x+245,y,ROW)
            text(x+193,branch_y-40,label,28,INK,True,'ma')
    draw.rounded_rectangle((50,980,1750,1195),radius=18,fill='#eff5f5',outline=GRID,width=2)
    text(72,1000,'Detalle de un pulsador',28,bold=True)
    text(72,1050,'Columna C',25,COL,True)
    switch(236,1070)
    text(465,1050,'Fila F',25,ROW,True)
    text(347,1095,'1N4148',23)
    text(605,1000,'La banda del diodo (cátodo) va siempre hacia la fila.',28,bold=True)
    text(605,1044,'Cada columna lleva una resistencia de 10 kΩ a 3V3.',26)
    text(605,1082,'Punto = unión eléctrica. Puente = cruce sin conexión.',26)
    text(72,1150,'* Leche: F4 C4 asignada según el orden real; falta comprobar el contacto físico.',25,ROW,True)
    text(55,1210,'Numeración J4 según el esquema oficial de la versión táctil de Waveshare.',22,'#526671')
    image.save(ROOT / 'referencias/Esquema-teclado-matriz.png')


if __name__ == '__main__':
    main()
