#include "llc_engine.h"

sttc	::llc::err_t	detectAABB				(cnst ::llc::SRigidBodyIntegrator & integrator, ::llc::u2_t bodyA, ::llc::u2_t bodyB, ::llc::SContact & contactCache, ::llc::apod<::llc::SContact> & contactsDetected) { (void)integrator, (void)bodyA, (void)bodyB, (void)contactCache, (void)contactsDetected; return 0; }
sttc	::llc::err_t	detectCylinder			(cnst ::llc::SRigidBodyIntegrator & integrator, ::llc::u2_t bodyA, ::llc::u2_t bodyB, ::llc::SContact & contactCache, ::llc::apod<::llc::SContact> & contactsDetected) { (void)integrator, (void)bodyA, (void)bodyB, (void)contactCache, (void)contactsDetected; return 0; }
sttc	::llc::err_t	detectCylinderAABB		(cnst ::llc::SRigidBodyIntegrator & integrator, ::llc::u2_t cylinder, ::llc::u2_t aabb, ::llc::SContact & contactCache, ::llc::apod<::llc::SContact> & contactsDetected) { (void)integrator, (void)cylinder, (void)aabb, (void)contactCache, (void)contactsDetected; return 0; }

sttc	::llc::err_t	detectSphere			(cnst ::llc::SRigidBodyIntegrator & integrator, ::llc::u2_t rigidBodyA, ::llc::u2_t rigidBodyB, ::llc::SContact & contactCache, ::llc::apod<::llc::SContact> & contactsDetected) {
	cnst ::llc::n3f2_t			& radiusA				= integrator.BoundingVolumes[rigidBodyA].HalfSizes;
	cnst ::llc::n3f2_t			& positionA				= integrator.Centers[rigidBodyA].Position;
	cnst ::llc::n3f2_t			& radiusB				= integrator.BoundingVolumes[rigidBodyB].HalfSizes;
	cnst ::llc::n3f2_t			& positionB				= integrator.Centers[rigidBodyB].Position;

	cnst float					maxDistance				= radiusA.x + radiusB.x;
	cnst float					collisionThreshold		= maxDistance * maxDistance;
	contactCache.CenterDistance	= positionB - positionA;
	cnst float					distanceSquared			= (float)contactCache.CenterDistance.LengthSquared();
	if(distanceSquared >= collisionThreshold) 
		return 0;

	contactCache.DistanceLength	= distanceSquared ? sqrt(distanceSquared) : 0.0f;
	if_fail_fe(contactsDetected.push_back(contactCache));
	return ::llc::err_t(1 + rigidBodyB);
}

sttc	::llc::err_t	detectSphereAABB		(cnst ::llc::SRigidBodyIntegrator & integrator, ::llc::u2_t bodySphere, ::llc::u2_t bodyAABB    , ::llc::SContact & contactCache, ::llc::apod<::llc::SContact> & contactsDetected) { (void)integrator, (void)bodySphere, (void)bodyAABB, (void)contactCache, (void)contactsDetected; return 0; }
sttc	::llc::err_t	detectSphereCylinder	(cnst ::llc::SRigidBodyIntegrator & integrator, ::llc::u2_t bodySphere, ::llc::u2_t bodyCylinder, ::llc::SContact & contactCache, ::llc::apod<::llc::SContact> & contactsDetected) { (void)integrator, (void)bodySphere, (void)bodyCylinder, (void)contactCache, (void)contactsDetected; return 0; }
sttc	::llc::err_t	detectSame				(cnst ::llc::SRigidBodyIntegrator & integrator, ::llc::BOUNDING_TYPE bvA, ::llc::u2_t rigidBodyA, ::llc::u2_t rigidBodyB, ::llc::SContact & contactCache, ::llc::apod<::llc::SContact> & contactsDetected) {
	::llc::err_t				result					= -1;
	switch(bvA) {
	default								: warning_printf("Unsupported type: (%i) %s.", bvA, ::llc::get_value_namep(bvA)); break; 
	case ::llc::BOUNDING_TYPE_Sphere	: result = ::detectSphere  (integrator, rigidBodyA, rigidBodyB, contactCache, contactsDetected); break; 
	case ::llc::BOUNDING_TYPE_Cylinder	: result = ::detectCylinder(integrator, rigidBodyA, rigidBodyB, contactCache, contactsDetected); break; 
	case ::llc::BOUNDING_TYPE_AABB		: result = ::detectAABB    (integrator, rigidBodyA, rigidBodyB, contactCache, contactsDetected); break; 
	} // switch bvA
	return result;
}

sttc	::llc::err_t	collisionDetectAny		(cnst ::llc::SRigidBodyIntegrator & integrator, ::llc::BOUNDING_TYPE bvA, ::llc::BOUNDING_TYPE bvB, ::llc::u2_t rigidBodyA, ::llc::u2_t rigidBodyB, ::llc::SContact & contactCache, ::llc::apod<::llc::SContact> & contactsDetected) {
	::llc::err_t				result					= 0;
	if(bvA == bvB) 
		return detectSame(integrator, bvA, rigidBodyA, rigidBodyB, contactCache, contactsDetected);

	switch(bvA) {
	case ::llc::BOUNDING_TYPE_Sphere	: 
		switch(bvB) { // rigid body A is Sphere
		case ::llc::BOUNDING_TYPE_AABB		: if_true_i(result = ::detectSphereAABB		(integrator, rigidBodyA, rigidBodyB, contactCache, contactsDetected)); break; 
		case ::llc::BOUNDING_TYPE_Cylinder	: if_true_i(result = ::detectSphereCylinder	(integrator, rigidBodyA, rigidBodyB, contactCache, contactsDetected)); break; 
		}  // switch bvB
		break;
	case ::llc::BOUNDING_TYPE_Cylinder	: 
		switch(bvB) { // rigid body A is Cylinder
		case ::llc::BOUNDING_TYPE_AABB		: if_true_i(result = ::detectCylinderAABB  (integrator, rigidBodyA, rigidBodyB, contactCache, contactsDetected)); break; 
		case ::llc::BOUNDING_TYPE_Sphere	: if_true_i(result = ::detectSphereCylinder(integrator, rigidBodyB, rigidBodyA, contactCache, contactsDetected)); break; 
		}  // switch bvB
		break;
	case ::llc::BOUNDING_TYPE_AABB		: 
		switch(bvB) { // rigid body A is AABB
		case ::llc::BOUNDING_TYPE_Cylinder	: if_true_i(result = ::detectCylinderAABB(integrator, rigidBodyB, rigidBodyA, contactCache, contactsDetected)); break; 
		case ::llc::BOUNDING_TYPE_Sphere	: if_true_i(result = ::detectSphereAABB  (integrator, rigidBodyB, rigidBodyA, contactCache, contactsDetected)); break; 
		}  // switch bvB
		break;
	} // switch bvA
	return result;
}

llc::err_t   llc::collisionDetect	(cnst ::llc::SEngine & engine, double totalSeconds, ::llc::apod<::llc::SContact> & contactsDetected) {
	::llc::u2_t					count					= contactsDetected.size();
	for(::llc::SContact	contact	= {totalSeconds}; contact.EntityA < engine.Entities.size(); ++contact.EntityA) {
		cnst ::llc::SEntity	& entityA				= engine.Entities[contact.EntityA];
		if(entityA.RigidBody >= engine.Integrator.Flags.size())
			continue;

		cnst ::llc::SBodyFlags		& flagsA				= engine.Integrator.Flags[entityA.RigidBody];
		if(false == flagsA.Collides)
			continue;

		for(contact.EntityB = contact.EntityA + 1; contact.EntityB < engine.Entities.size(); ++contact.EntityB) {
			cnst ::llc::SEntity	& entityB				= engine.Entities[contact.EntityB];
			if(entityB.RigidBody >= engine.Integrator.Flags.size())
				continue;

			cnst ::llc::SBodyFlags		& flagsB				= engine.Integrator.Flags[entityB.RigidBody];
			if(false == flagsB.Collides)
				continue;

			if_fail_fe(::collisionDetectAny(engine.Integrator, (::llc::BOUNDING_TYPE)flagsA.BVType, (::llc::BOUNDING_TYPE)flagsB.BVType, entityA.RigidBody, entityB.RigidBody, contact, contactsDetected));
		}
	}
	//ginfo_if(contactsDetected.size() - count, "%i collisions detected.", contactsDetected.size() - count);
	return contactsDetected.size() - count;
}

//				"\nEntityA       : %i"
//				"\nEntityB       : %i"
//				"\nCenterDistance: " N3_F32
//				"\nDistanceLength: %f"
//				, contact.EntityA
//				, contact.EntityB
//				, llc_xyz(contact.CenterDistance)
//				, contact.DistanceLength
//				);
