#version 430 core

in vec3 vColor;
out vec4 fragColor;

void main() {
    // Просто красим точку в её цвет
    // В будущем здесь нарисуем круглую текстуру через gl_PointCoord
    fragColor = vec4(vColor, 1.0);
}