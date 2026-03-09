#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "EmitterTypes.h"
#include "FactoryTemplate.h"
//// Stub Class
//class FL_API FLEmitterManager : public Module
//{
//public:
//	void Init();
//	void Update() {}
//	void Shutdown() {}
//
//	EmitterType* GetEmitter(const std::string_view& emitterTypeName);
//
//	static std::string Name() { return "FLEmitterManager"; }
//	typedef std::function<void(ParticleInstance&)> EmitterFunction;
//	typedef std::unordered_map<std::string, EmitterFunction> EmitterFunctionMap;
//private:
//	EmitterFunctionMap mOnSpawn;
//	EmitterFunctionMap mOnUpdate;
//	EmitterFunctionMap mOnDeath;
//};