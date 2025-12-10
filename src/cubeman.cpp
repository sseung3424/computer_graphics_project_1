//
// Display a color cube
//
// Colors are assigned to each vertex and then the rasterizer interpolates
//   those colors across the triangles.  We us an orthographic projection
//   as the default projetion.

#include "cube.h"
#include "sphere.h"
#include "texture.hpp"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/transform.hpp"

glm::mat4 projectMat;
glm::mat4 viewMat;

GLuint cubeProjectID, cubeViewID, cubeModelID;
GLuint sphereProjectID, sphereViewID, sphereModelID;

Sphere sphere(50, 50);

float rotAngle = 0.0f;
int isSideView = true;
int isShoulderView = false;
int isFrontView = false;

int isDrawingCar = false;

typedef glm::vec4  color4;
typedef glm::vec4  point4;
typedef glm::vec4  normal4;
typedef glm::vec4  texcoord4;

GLuint cubeVAO;
GLuint sphereVAO;

GLuint cubeProgram;
GLuint sphereProgram;

GLuint cubeTexture;
GLuint sphereTexture;

const int NumVertices = 36; //(6 faces)(2 triangles/face)(3 vertices/triangle)

point4 points[NumVertices];
color4 colors[NumVertices];
normal4 normals[NumVertices];
texcoord4 texCoords[NumVertices];

// Vertices of a unit cube centered at origin, sides aligned with axes
point4 vertices[8] = {
	point4(-0.5, -0.5, 0.5, 1.0),
	point4(-0.5, 0.5, 0.5, 1.0),
	point4(0.5, 0.5, 0.5, 1.0),
	point4(0.5, -0.5, 0.5, 1.0),
	point4(-0.5, -0.5, -0.5, 1.0),
	point4(-0.5, 0.5, -0.5, 1.0),
	point4(0.5, 0.5, -0.5, 1.0),
	point4(0.5, -0.5, -0.5, 1.0)
};

// RGBA colors
color4 vertex_colors[8] = {
	color4(0.0, 0.0, 0.0, 1.0),  // black
	color4(0.0, 1.0, 1.0, 1.0),   // cyan
	color4(1.0, 0.0, 1.0, 1.0),  // magenta
	color4(1.0, 1.0, 0.0, 1.0),  // yellow
	color4(1.0, 0.0, 0.0, 1.0),  // red
	color4(0.0, 1.0, 0.0, 1.0),  // green
	color4(0.0, 0.0, 1.0, 1.0),  // blue
	color4(1.0, 1.0, 1.0, 1.0)  // white
};

//----------------------------------------------------------------------------

// quad generates two triangles for each face and assigns colors
//    to the vertices
int Index = 0;
void
quad(int a, int b, int c, int d)
{
	glm::vec3 p0 = glm::vec3(vertices[a]);
	glm::vec3 p1 = glm::vec3(vertices[b]);
	glm::vec3 p2 = glm::vec3(vertices[c]);

	glm::vec3 n3 = glm::normalize(glm::cross(p1 - p0, p2 - p0));

	normal4 N(n3, 0.0f);

	auto push = [&](int v, float u, float vv)
		{
			points[Index] = vertices[v];
			colors[Index] = vertex_colors[7];
			normals[Index] = N;                     
			texCoords[Index] = texcoord4(u, vv, 0.0f, 0.0f); 
			++Index;
		};

	push(a, 0.0f, 0.0f);
	push(b, 1.0f, 0.0f);
	push(c, 1.0f, 1.0f);

	push(a, 0.0f, 0.0f);
	push(c, 1.0f, 1.0f);
	push(d, 0.0f, 1.0f);
}

//----------------------------------------------------------------------------

// generate 12 triangles: 36 vertices and 36 colors
void
colorcube()
{
	quad(1, 0, 3, 2);
	quad(2, 3, 7, 6);
	quad(3, 0, 4, 7);
	quad(6, 5, 1, 2);
	quad(4, 5, 6, 7);
	quad(5, 4, 0, 1);
}

//----------------------------------------------------------------------------

// OpenGL initialization
void
init_cube()
{
	colorcube();

	// Create a vertex array object
	glGenVertexArrays(1, &cubeVAO);
	glBindVertexArray(cubeVAO);

	// Create and initialize a buffer object
	GLuint buffer;
	glGenBuffers(1, &buffer);
	glBindBuffer(GL_ARRAY_BUFFER, buffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors) + sizeof(normals) + sizeof(texCoords),
		NULL, GL_STATIC_DRAW);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
	glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(colors), colors);
	glBufferSubData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors), sizeof(normals), normals);
	glBufferSubData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors) + sizeof(normals), sizeof(texCoords), texCoords);

	// Load shaders and use the resulting shader program
	cubeProgram = InitShader("src/vshader.glsl", "src/fshader.glsl");
	glUseProgram(cubeProgram);

	// set up vertex arrays
	GLuint vPosition = glGetAttribLocation(cubeProgram, "vPosition");
	glEnableVertexAttribArray(vPosition);
	glVertexAttribPointer(vPosition, 4, GL_FLOAT, GL_FALSE, 0,
		BUFFER_OFFSET(0));

	GLuint vColor = glGetAttribLocation(cubeProgram, "vColor");
	glEnableVertexAttribArray(vColor);
	glVertexAttribPointer(vColor, 4, GL_FLOAT, GL_FALSE, 0,
		BUFFER_OFFSET(sizeof(points)));

	GLuint vNormal = glGetAttribLocation(cubeProgram, "vNormal");
	glEnableVertexAttribArray(vNormal);
	glVertexAttribPointer(vNormal, 4, GL_FLOAT, GL_FALSE, 0,
		BUFFER_OFFSET(sizeof(points) + sizeof(colors)));

	GLuint vTexCoord = glGetAttribLocation(cubeProgram, "vTexCoord");
	glEnableVertexAttribArray(vTexCoord);
	glVertexAttribPointer(vTexCoord, 4, GL_FLOAT, GL_FALSE, 0,
		BUFFER_OFFSET(sizeof(points) + sizeof(colors) + sizeof(normals)));

	cubeProjectID = glGetUniformLocation(cubeProgram, "mProject");
	cubeViewID = glGetUniformLocation(cubeProgram, "mView");
	cubeModelID = glGetUniformLocation(cubeProgram, "mModel");

	cubeTexture = loadBMP_custom("grass.bmp");

	glUseProgram(cubeProgram);

	GLint texLoc = glGetUniformLocation(cubeProgram, "tex");
	glUniform1i(texLoc, 0); 

	projectMat = glm::perspective(glm::radians(65.0f), 1.0f, 0.1f, 100.0f);
	viewMat = glm::lookAt(glm::vec3(0, 0, 2), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

	glEnable(GL_DEPTH_TEST);
	glClearColor(0.0, 0.0, 0.0, 1.0);
}

void
init_sphere()
{
	// Create a vertex array object
	glGenVertexArrays(1, &sphereVAO);
	glBindVertexArray(sphereVAO);

	// Create and initialize a buffer object
	GLuint buffer;
	glGenBuffers(1, &buffer);
	glBindBuffer(GL_ARRAY_BUFFER, buffer);

	int vertSize = sizeof(sphere.verts[0]) * sphere.verts.size();
	int normalSize = sizeof(sphere.normals[0]) * sphere.normals.size();
	int texSize = sizeof(sphere.texCoords[0]) * sphere.texCoords.size();
	glBufferData(GL_ARRAY_BUFFER, vertSize + normalSize + texSize,
		NULL, GL_STATIC_DRAW);
	glBufferSubData(GL_ARRAY_BUFFER, 0, vertSize, sphere.verts.data());
	glBufferSubData(GL_ARRAY_BUFFER, vertSize, normalSize, sphere.normals.data());
	glBufferSubData(GL_ARRAY_BUFFER, vertSize + normalSize, texSize, sphere.texCoords.data());

	// Load shaders and use the resulting shader program
	sphereProgram = InitShader("src/vshader.glsl", "src/fshader.glsl");
	glUseProgram(sphereProgram);

	// set up vertex arrays
	GLuint vPosition = glGetAttribLocation(sphereProgram, "vPosition");
	glEnableVertexAttribArray(vPosition);
	glVertexAttribPointer(vPosition, 4, GL_FLOAT, GL_FALSE, 0,
		BUFFER_OFFSET(0));

	GLuint vNormal = glGetAttribLocation(sphereProgram, "vNormal");
	glEnableVertexAttribArray(vNormal);
	glVertexAttribPointer(vNormal, 4, GL_FLOAT, GL_FALSE, 0,
		BUFFER_OFFSET(vertSize));

	GLuint vTexCoord = glGetAttribLocation(sphereProgram, "vTexCoord");
	glEnableVertexAttribArray(vTexCoord);
	glVertexAttribPointer(vTexCoord, 2, GL_FLOAT, GL_FALSE, 0,
		BUFFER_OFFSET(vertSize + normalSize));


	sphereProjectID = glGetUniformLocation(sphereProgram, "mProject");
	projectMat = glm::perspective(glm::radians(65.0f), 1.0f, 0.1f, 100.0f);
	glUniformMatrix4fv(sphereProjectID, 1, GL_FALSE, &projectMat[0][0]);

	sphereViewID = glGetUniformLocation(sphereProgram, "mView");
	viewMat = glm::lookAt(glm::vec3(0, 0, 3), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
	glUniformMatrix4fv(sphereViewID, 1, GL_FALSE, &viewMat[0][0]);

	sphereModelID = glGetUniformLocation(sphereProgram, "mModel");
	glm::mat4 modelMat = glm::mat4(1.0f);
	glUniformMatrix4fv(sphereModelID, 1, GL_FALSE, &modelMat[0][0]);

	// Load the texture using any two methods
	sphereTexture = loadBMP_custom("earth.bmp");
	//GLuint Texture = loadDDS("uvtemplate.DDS");

	glUseProgram(sphereProgram);

	GLint texLoc = glGetUniformLocation(sphereProgram, "tex");
	glUniform1i(texLoc, 0);

	glEnable(GL_DEPTH_TEST);
	glClearColor(0.0, 0.0, 0.0, 1.0);
}

//----------------------------------------------------------------------------

// 재생 시간
float animTime = 0.0f;
// 한 사이클 길이
const float CYCLE = 3.0f;

// keyframe 
const int K = 7;
float tKeys[K] = { 0.0f, 0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f };

float body[K] = { 0, 10, 20, 10, 0, -10, 0 };
float head[K] = { 0, 20, 40, 20, 0, -20, 0 };

float uarmL[K] = { 0, -60, -120, -180, -240, -300, -360 };
float uarmR[K] = { -180, -240, -300, -360, -420, -480, -540 };

float larmL[K] = { 140, 240, 300, 360, 400, 420, 500 };
float larmR[K] = { 10, 50, 70, 100, 200, 300, 370 };

float ulegL[K] = { 15, -15, 15, -15, 15, -15, 15 };
float ulegR[K] = { -15, 15, -15, 15, -15, 15, -15 };

float llegL[K] = { 0, -30, 0, -30, 0, -30, 0 };
float llegR[K] = { -30, 0, -30, 0, -30, 0, -30 };

// interpolation
inline float lerp(float a, float b, float u) { return a + (b - a) * u; }

float sampleKeys(const float* tk, const float* vk, int n, float t, float period)
{
	t = fmodf(t, period);
	if (t < 0) t += period;

	int i1 = 1;
	while (i1 < n && t >= tk[i1]) ++i1;

	if (i1 == n) return vk[n - 1];

	int i0 = i1 - 1;
	float t0 = tk[i0], t1 = tk[i1];
	float u = (t - t0) / (t1 - t0);

	return lerp(vk[i0], vk[i1], u);
}

// cubeman 핵심 로직
void drawCubeman(glm::mat4 manMat)
{
	glm::mat4 pvmMat;

	glm::mat4 bodyMat;
	glm::mat4 headMat;
	glm::mat4 uarmMat[2];
	glm::mat4 uarmMat_s[2];
	glm::mat4 larmMat[2];
	glm::mat4 ulegMat[2];
	glm::mat4 ulegMat_s[2];
	glm::mat4 llegMat[2];

	glm::vec3 headPos;
	glm::vec3 armPos[2];
	glm::vec3 legPos[2];

	headPos = glm::vec3(0.0, 0.8, 0.0); // head

	armPos[0] = glm::vec3(0.45, 0.1, 0.0); // left upper arm
	armPos[1] = glm::vec3(-0.45, 0.1, 0.0); // right upper arm

	legPos[0] = glm::vec3(0.2, -0.85, 0.0); // left upper leg
	legPos[1] = glm::vec3(-0.2, -0.85, 0.0); // right upper leg

	// keyframe
	float boDeg;
	boDeg = sampleKeys(tKeys, body, K, animTime, CYCLE);

	// body
	glm::mat4 bodyMat_s;
	bodyMat = glm::rotate(manMat, glm::radians(-90.0f), glm::vec3(1, 0, 0));
	bodyMat = glm::rotate(bodyMat, glm::radians(boDeg), glm::vec3(0, 1, 0));
	bodyMat_s = glm::scale(bodyMat, glm::vec3(0.6, 1.0, 0.3));
	glUniformMatrix4fv(cubeModelID, 1, GL_FALSE, &bodyMat_s[0][0]);
	glDrawArrays(GL_TRIANGLES, 0, NumVertices);

	// keyframe
	float heDeg;
	heDeg = sampleKeys(tKeys, head, K, animTime, CYCLE);

	// head
	headMat = glm::translate(bodyMat, headPos);  //P*V*C*T*S*v
	headMat = glm::rotate(headMat, glm::radians(heDeg), glm::vec3(0, 1, 0));
	headMat = glm::scale(headMat, glm::vec3(0.3, 0.3, 0.3));

	// sphere program/VAO
	glUseProgram(sphereProgram);
	glBindVertexArray(sphereVAO);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, sphereTexture);

	glUniformMatrix4fv(sphereProjectID, 1, GL_FALSE, &projectMat[0][0]);
	glUniformMatrix4fv(sphereViewID, 1, GL_FALSE, &viewMat[0][0]);
	glUniformMatrix4fv(sphereModelID, 1, GL_FALSE, &headMat[0][0]);

	// draw sphere
	glDrawArrays(GL_TRIANGLES, 0, (GLsizei)sphere.verts.size());

	// cube program/VAO
	glUseProgram(cubeProgram);
	glBindVertexArray(cubeVAO);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, cubeTexture);

	// keyframe
	float shDeg[2], elDeg[2];
	shDeg[0] = sampleKeys(tKeys, uarmL, K, animTime, CYCLE); // L
	shDeg[1] = sampleKeys(tKeys, uarmR, K, animTime, CYCLE); // R
	elDeg[0] = sampleKeys(tKeys, larmL, K, animTime, CYCLE);
	elDeg[1] = sampleKeys(tKeys, larmR, K, animTime, CYCLE);

	// upper arm
	for (int i = 0; i < 2; i++)
	{
		uarmMat[i] = glm::translate(bodyMat, armPos[i]);  //P*V*C*T*S*v
		uarmMat[i] = glm::translate(uarmMat[i], { 0.0f, 0.4f, 0.0f });
		uarmMat[i] = glm::rotate(uarmMat[i], glm::radians(shDeg[i]), glm::vec3(1, 0, 0));
		uarmMat[i] = glm::translate(uarmMat[i], { 0.0f, -0.4f, 0.0f });
		uarmMat_s[i] = glm::scale(uarmMat[i], glm::vec3(0.25, 0.8, 0.3));
		glUniformMatrix4fv(cubeModelID, 1, GL_FALSE, &uarmMat_s[i][0][0]);
		glDrawArrays(GL_TRIANGLES, 0, NumVertices);
	}

	// lower arm
	for (int i = 0; i < 2; i++)
	{
		larmMat[i] = glm::translate(uarmMat[i], { 0.0, -0.8, 0.0 });  //P*V*C*T*S*v
		larmMat[i] = glm::translate(larmMat[i], { 0.0f, 0.4f, 0.0f });
		larmMat[i] = glm::rotate(larmMat[i], glm::radians(elDeg[i]), glm::vec3(1, 0, 0));
		larmMat[i] = glm::translate(larmMat[i], { 0.0f, -0.4f, 0.0f });
		larmMat[i] = glm::scale(larmMat[i], glm::vec3(0.25, 0.8, 0.3));
		glUniformMatrix4fv(cubeModelID, 1, GL_FALSE, &larmMat[i][0][0]);
		glDrawArrays(GL_TRIANGLES, 0, NumVertices);
	}

	// keyframe
	float hipDeg[2], kneeDeg[2];
	hipDeg[0] = sampleKeys(tKeys, ulegL, K, animTime, CYCLE);  // L hip
	hipDeg[1] = sampleKeys(tKeys, ulegR, K, animTime, CYCLE);  // R hip
	kneeDeg[0] = sampleKeys(tKeys, llegL, K, animTime, CYCLE);  // L knee
	kneeDeg[1] = sampleKeys(tKeys, llegR, K, animTime, CYCLE);  // R knee

	// upper leg
	for (int i = 0; i < 2; i++)
	{
		ulegMat[i] = glm::translate(bodyMat, legPos[i]);  //P*V*C*T*S*v
		ulegMat[i] = glm::translate(ulegMat[i], { 0.0f, 0.4f, 0.0f });
		ulegMat[i] = glm::rotate(ulegMat[i], glm::radians(hipDeg[i]), glm::vec3(1, 0, 0));
		ulegMat[i] = glm::translate(ulegMat[i], { 0.0f, -0.4f, 0.0f });
		ulegMat_s[i] = glm::scale(ulegMat[i], glm::vec3(0.25, 0.8, 0.3));
		glUniformMatrix4fv(cubeModelID, 1, GL_FALSE, &ulegMat_s[i][0][0]);
		glDrawArrays(GL_TRIANGLES, 0, NumVertices);
	}

	// lower leg
	for (int i = 0; i < 2; i++)
	{
		llegMat[i] = glm::translate(ulegMat[i], { 0.0, -0.8, 0.0 });  //P*V*C*T*S*v
		llegMat[i] = glm::translate(llegMat[i], { 0.0f, 0.4f, 0.0f });
		llegMat[i] = glm::rotate(llegMat[i], glm::radians(kneeDeg[i]), glm::vec3(1, 0, 0));
		llegMat[i] = glm::translate(llegMat[i], { 0.0f, -0.4f, 0.0f });
		llegMat[i] = glm::scale(llegMat[i], glm::vec3(0.25, 0.8, 0.3));
		glUniformMatrix4fv(cubeModelID, 1, GL_FALSE, &llegMat[i][0][0]);
		glDrawArrays(GL_TRIANGLES, 0, NumVertices);
	}
}

void display(void)
{
	glm::mat4 worldMat, pvmMat;
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	worldMat = glm::rotate(glm::mat4(1.0f), rotAngle, glm::vec3(1.0f, 1.0f, 0.0f));

	if (isSideView)
	{
		viewMat = glm::lookAt(glm::vec3(-4, 0, 0), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

	}
	else if (isShoulderView)
	{
		viewMat = glm::lookAt(glm::vec3(0, 2, 2), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
	}
	else if (isFrontView)
	{
		viewMat = glm::lookAt(glm::vec3(0, 1, -4), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
	}

	glUniformMatrix4fv(cubeViewID, 1, GL_FALSE, &viewMat[0][0]);

	drawCubeman(worldMat);

	glutSwapBuffers();
}

//----------------------------------------------------------------------------

void idle()
{
	static int prevTime = glutGet(GLUT_ELAPSED_TIME);
	int currTime = glutGet(GLUT_ELAPSED_TIME);

	float dt = (currTime - prevTime) * 0.001f;
	prevTime = currTime;

	animTime += dt;
	glutPostRedisplay();
}

//----------------------------------------------------------------------------

void
keyboard(unsigned char key, int x, int y)
{
	switch (key) {
	case '1':
		isSideView = true;
		isShoulderView = false;
		isFrontView = false;
		break;
	case '2':
		isSideView = false;
		isShoulderView = true;
		isFrontView = false;
		break;
	case '3':
		isSideView = false;
		isShoulderView = false;
		isFrontView = true;
		break;
	case 033:  // Escape key
	case 'q': case 'Q':
		exit(EXIT_SUCCESS);
		break;
	}
}

//----------------------------------------------------------------------------

void resize(int w, int h)
{
	float ratio = (float)w / (float)h;
	glViewport(0, 0, w, h);

	projectMat = glm::perspective(glm::radians(65.0f), ratio, 0.1f, 100.0f);

	glUseProgram(cubeProgram);
	glUniformMatrix4fv(cubeProjectID, 1, GL_FALSE, &projectMat[0][0]);

	glUseProgram(sphereProgram);
	glUniformMatrix4fv(sphereProjectID, 1, GL_FALSE, &projectMat[0][0]);


	glutPostRedisplay();
}

//----------------------------------------------------------------------------

int
main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(512, 512);
	glutInitContextVersion(3, 2);
	glutInitContextProfile(GLUT_CORE_PROFILE);
	glutCreateWindow("Color Car");

	glewInit();

	init_cube();
	init_sphere();

	glutDisplayFunc(display);
	glutKeyboardFunc(keyboard);
	glutReshapeFunc(resize);
	glutIdleFunc(idle);

	glutMainLoop();
	return 0;
}
