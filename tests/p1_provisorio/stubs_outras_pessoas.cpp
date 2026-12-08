// STUBS PROVISÓRIOS — usados SÓ pelo build provisório da Pessoa 1.
//
// Os transform() são declarados em cada objeto (contrato), mas a implementação
// é da Pessoa 2 (src/math/ObjectTransforms.cpp). Como esse arquivo ainda não
// existe, o linker precisa destas versões vazias para montar o test_geometry.
// Quando o ObjectTransforms.cpp real existir, este arquivo deixa de ser usado.
#include <iostream>
#include "Sphere.h"
#include "Cylinder.h"
#include "Cone.h"
#include "Quad.h"
#include "Mesh.h"

static void warnStub(const std::string& name)
{
    std::cout << "[stub] transform() ainda nao implementado (Pessoa 2): " << name << "\n";
}

void Sphere::transform(const Matrix4&)   { warnStub(name); }
void Cylinder::transform(const Matrix4&) { warnStub(name); }
void Cone::transform(const Matrix4&)     { warnStub(name); }
void Quad::transform(const Matrix4&)     { warnStub(name); }
void Mesh::transform(const Matrix4&)     { warnStub(name); }
