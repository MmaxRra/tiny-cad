#pragma once

#include <glm/glm.hpp>

class Camera {

public:

	Camera() = default;
	~Camera() = default;

	// camera sets
	void pan(float dx, float dy, float viewportHeight);		// move the camera target with some offset..
	void orbit(float deltaYaw, float deltaPitch);			// based on mouse events, change position of camera in orbit..
	void zoom(float factor);								// based on mouse scroll events, change distance from center of its target..
	
	void resetView();										// set standard camera position: yaw, pitch, distance
	void focusOn(glm::vec3 point);							// change point of intresset (target point) camera is looking at
	void frameBounds(glm::vec3 min, glm::vec3 max);

	void setTarget(glm::vec3 point);						// NOTE: set target does the same thing as focusOn.. keep one
	void setDistance(float d);								// set cameras distance from the target point
	void setAngles(float yaw, float pitch);					// set cameras pitch, yaw
		
	void setAspect(float aspect);							
	void setOrthographic(bool set);							
	void setFov(float degrees);

	// camera outputs
	glm::mat4 getViewMatrix() const;
	glm::mat4 getProjectionMatrix() const;
	glm::mat4 getViewProjection() const;

	glm::vec3 getPosition() const;
	glm::vec3 getForward() const;
	glm::vec3 getRight() const;
	glm::vec3 getUp() const;

	float getDistance() const;
	float getPitch() const;
	float getYaw() const;
	float getFov() const;

	glm::vec3 getTarget() const;
	bool isOrthographic() const;

private:

	// standard values
	static constexpr glm::vec3 WorldUp = glm::vec3(0.0f, 1.0f, 0.0f);		// cameras definition of up (toward y)				NOTE: not changing this here means a translation 
 	static constexpr float maxDistance = 20000.0f;							// maxDistance of camera from x0.0, z0.0 plane			  step at file conversion (stl, obj) which  
	static constexpr float minDistance = 0.5f;								// minDistance of camera from x0.0, z0.0 plane			  which uses z as references for up.
	static constexpr float pitchLimit  = glm::radians(89.0f); // +-			// oitch limit of camera (avoids flipping)

	static constexpr glm::vec3 DefaultTarget = glm::vec3(0.0f);				// look at world origo as standard
	static constexpr float DefaultDistance	 = 100.0f;
	static constexpr float DefaultYaw        = 45.5f;
	static constexpr float DefaultPitch      = 30.0f;						

	// camera state
	glm::vec3 m_target = DefaultTarget;					
	float m_distance   = DefaultDistance;									
	float m_yaw		   = glm::radians(DefaultYaw);							
	float m_pitch	   = glm::radians(DefaultPitch);						

	float m_fov        = glm::radians(45.0f);								
	float m_aspect     = 16.0f / 9.0f;										// 16:9 screen defined as default
	bool  m_isOrtho    = false;

	void clampState();				// ensures pitch is within limit
	void wrapYaw();					// ensures yaw stays 0 - 360*

	glm::vec2 nearFar() const;		// calculates the near/far plane used in projection matrix calculations
	float visibleHeight() const;	// the height visible to the camera between bottom to top of screen 
};