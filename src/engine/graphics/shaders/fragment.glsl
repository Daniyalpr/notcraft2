#version 330 core

out vec4 FragColor;
in vec2 TexCoord;
in float LightLevel;

uniform sampler2D ourTexture;
void main(){
    	vec4 texColor = texture(ourTexture, TexCoord);
        FragColor = vec4(texColor.rgb * LightLevel, texColor.a);
}
