#version 430 core

// Входные данные из C++ (из буфера)
layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec3 vertexColor;

// Выходные данные для фрагментного шейдера
out vec3 vColor;

// Матрица камеры (Model-View-Projection)
uniform mat4 mvp;

void main() {
    vColor = vertexColor;
    
    // Переводим 3D координату в 2D экранную
    gl_Position = mvp * vec4(vertexPosition, 1.0);

    // Размер точки. 
    // Можно сделать зависимость от дистанции: 100.0 / gl_Position.w
    gl_PointSize = 2.0; 
}